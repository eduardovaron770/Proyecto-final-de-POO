#include "Scrabble.h"
#include "../nucleo/Consola.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <random>
#include <chrono>

Scrabble::Scrabble(const Diccionario* diccionarioCompartido)
    : Juego(TipoJuego::SCRABBLE),
      diccionario(diccionarioCompartido),
      pasesConsecutivos(0),
      indiceGanador(-1),
      ultimoEvento("Partida de Scrabble iniciada.") {}

Scrabble::~Scrabble() {}

bool Scrabble::iniciarNuevaPartida(const std::vector<Jugador*>& participantes) {
    if (diccionario == nullptr || diccionario->estaVacio()) {
        return false;
    }
    if (participantes.size() < 2 || participantes.size() > 4) {
        return false;
    }

    limpiarJugadores();
    jugadores = participantes;

    tablero.limpiar();
    bolsa.inicializarBolsaEstandar();
    bolsa.barajar();

    manos.clear();
    manos.resize(jugadores.size());
    jugadoresEmpatados.assign(jugadores.size(), false);
    puntosObtenidosPartida.assign(jugadores.size(), 0);
    puntosDescontadosPartida.assign(jugadores.size(), 0);

    for (size_t j = 0; j < jugadores.size(); ++j) {
        jugadores[j]->setPuntaje(0);
        manos[j].rellenarDesdeBolsa(bolsa);
        if (manos[j].cantidad() != ManoScrabble::CAPACIDAD_MAXIMA) {
            return false;
        }
    }

    // Seccion 4.1: Participante inicial seleccionado aleatoriamente
    unsigned seed = static_cast<unsigned>(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
    std::mt19937 gen(seed);
    std::uniform_int_distribution<size_t> dist(0, jugadores.size() - 1);
    indiceTurnoActual = static_cast<int>(dist(gen));

    numeroTurno = 1;
    pasesConsecutivos = 0;
    indiceGanador = -1;
    estado = EstadoPartida::EN_CURSO;
    ultimoEvento = "Inicia aleatoriamente " +
                   jugadores[static_cast<size_t>(indiceTurnoActual)]->getAlias() +
                   ". La primera palabra debe pasar por el centro (5,5).";
    return true;
}

void Scrabble::mostrarEstado() const {
    Consola::imprimirTitulo("PARTIDA DE SCRABBLE ADAPTADO (10x10)");
    std::cout << "Turno #" << numeroTurno
              << " | Fichas en bolsa: " << bolsa.cantidad()
              << " | Pases consecutivos: " << pasesConsecutivos
              << "/" << jugadores.size() << "\n";
    std::cout << "Ultimo suceso: " << ultimoEvento << "\n";
    Consola::imprimirSeparador();

    std::cout << "MARCADOR:\n";
    for (size_t i = 0; i < jugadores.size(); ++i) {
        bool esActual = (static_cast<int>(i) == indiceTurnoActual &&
                         estado == EstadoPartida::EN_CURSO);
        std::cout << (esActual ? " -> " : "    ")
                  << std::left << std::setw(18) << jugadores[i]->getAlias()
                  << (jugadores[i]->esBot() ? "[BOT]    " : "[HUMANO] ")
                  << "Puntaje: " << std::setw(6) << jugadores[i]->getPuntaje()
                  << "Fichas en atril: " << manos[i].cantidad() << "\n";
    }

    Consola::imprimirSeparador();
    tablero.imprimir();
    Consola::imprimirSeparador();
}

bool Scrabble::intentarColocarPalabra(int indiceJugador,
                                      const JugadaScrabble& jugada,
                                      std::string& mensajeError) {
    ResultadoEvaluacionJugada eval = tablero.evaluarJugada(jugada, *diccionario);
    if (!eval.valida) {
        mensajeError = eval.mensajeError;
        return false;
    }

    ManoScrabble& mano = manos[static_cast<size_t>(indiceJugador)];
    if (!mano.puedeFormarSubconjunto(eval.letrasRequeridasDeMano)) {
        mensajeError = "No tienes en tu atril las letras necesarias para formar esa palabra.";
        return false;
    }

    std::vector<FichaScrabble> usadas;
    mano.extraerPorLetras(eval.letrasRequeridasDeMano, usadas);
    tablero.aplicarJugada(jugada);
    mano.rellenarDesdeBolsa(bolsa);

    jugadores[static_cast<size_t>(indiceJugador)]->sumarPuntaje(eval.puntajeTotal);
    pasesConsecutivos = 0;

    std::ostringstream oss;
    oss << jugadores[static_cast<size_t>(indiceJugador)]->getAlias()
        << " formo ";
    for (size_t i = 0; i < eval.palabrasFormadas.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "'" << eval.palabrasFormadas[i] << "'";
    }
    oss << " y obtuvo +" << eval.puntajeTotal << " pts.";
    ultimoEvento = oss.str();
    return true;
}

int Scrabble::procesarTurnoHumano(int indiceJugador) {
    ManoScrabble& mano = manos[static_cast<size_t>(indiceJugador)];
    std::cout << "\nTurno de " << jugadores[static_cast<size_t>(indiceJugador)]->getAlias() << "\n";
    std::cout << "Tu atril: " << mano.aTextoNumerado() << "\n";

    while (true) {
        // Seccion 4.2: Solo se permite colocar letras o pasar (no cambiar fichas)
        std::cout << "\nOpciones:\n";
        std::cout << "  1. Colocar palabra en el tablero\n";
        std::cout << "  2. Pasar turno\n";
        std::cout << "  0. Pausar / Guardar / Salir de la partida\n";

        int opcion = Consola::leerEnteroEnRango("Seleccione una opcion: ", 0, 2);

        if (opcion == 0) {
            return 0;
        }

        if (opcion == 2) {
            pasesConsecutivos += 1;
            ultimoEvento = jugadores[static_cast<size_t>(indiceJugador)]->getAlias() +
                           " paso su turno.";
            Consola::imprimirMensaje(ultimoEvento);
            return 1;
        }

        if (opcion == 1) {
            std::string palabra = Consola::aMayusculas(
                Consola::leerCadenaNoVacia("Ingrese la palabra completa a formar (A-Z): ")
            );
            int fila = Consola::leerEnteroEnRango("Fila inicial (1 a 10): ", 1, 10);
            int col = Consola::leerEnteroEnRango("Columna inicial (1 a 10): ", 1, 10);

            char dir = 'H';
            while (true) {
                std::string dirStr = Consola::aMayusculas(
                    Consola::leerCadenaNoVacia("Direccion - Horizontal (H) o Vertical (V): ")
                );
                if (dirStr == "H" || dirStr == "V") {
                    dir = dirStr[0];
                    break;
                }
                Consola::imprimirError("Ingrese H o V.");
            }

            JugadaScrabble jugada(fila - 1, col - 1, dir, palabra);
            std::string errorJugada;
            if (intentarColocarPalabra(indiceJugador, jugada, errorJugada)) {
                Consola::imprimirMensaje(ultimoEvento);
                return 1;
            }

            Consola::imprimirError(errorJugada);
        }
    }
}

void Scrabble::generarJugadasBot(int indiceJugador, std::vector<JugadaScrabble>& candidatas) const {
    candidatas.clear();
    const ManoScrabble& mano = manos[static_cast<size_t>(indiceJugador)];
    const std::vector<FichaScrabble>& fichas = mano.obtenerTodas();
    if (fichas.empty()) {
        return;
    }

    static const char* VOCABULARIO_SEMILLA[] = {
        "LA", "EL", "EN", "DE", "NO", "SI", "SOL", "MAR", "LUZ", "PAN",
        "SAL", "DOS", "UNO", "RED", "RIO", "SUR", "VOZ", "PAZ", "DIA", "LEY",
        "CASA", "MESA", "LUNA", "VIDA", "AGUA", "AIRE", "ARTE", "ALTO", "AMOR",
        "DATO", "IDEA", "JUEGO", "LETRA", "PUNTO", "VALOR", "NIVEL", "ORDEN",
        "CARTA", "FICHA", "TABLA", "SALIR", "GANAR", "JUGAR", "PODER", "SABER",
        "TIEMPO", "MUNDO", "CAMPO", "NORTE", "OESTE", "FUEGO", "TIERRA", "ROCA",
        "ARBOL", "FLOR", "NUBE", "VIENTO", "CLARO", "LIBRO", "PAPEL", "LAPIZ"
    };
    const size_t totalSemillas = sizeof(VOCABULARIO_SEMILLA) / sizeof(VOCABULARIO_SEMILLA[0]);

    std::vector<std::string> palabrasCandidatas;
    for (size_t s = 0; s < totalSemillas; ++s) {
        std::string w(VOCABULARIO_SEMILLA[s]);
        if (diccionario->contienePalabra(w)) {
            palabrasCandidatas.push_back(w);
        }
    }

    for (size_t i = 0; i < fichas.size(); ++i) {
        for (size_t j = 0; j < fichas.size(); ++j) {
            if (i == j) continue;
            std::string w2;
            w2.push_back(fichas[i].getLetra());
            w2.push_back(fichas[j].getLetra());
            if (diccionario->contienePalabra(w2)) {
                palabrasCandidatas.push_back(w2);
            }

            for (size_t k = 0; k < fichas.size(); ++k) {
                if (k == i || k == j) continue;
                std::string w3 = w2;
                w3.push_back(fichas[k].getLetra());
                if (diccionario->contienePalabra(w3)) {
                    palabrasCandidatas.push_back(w3);
                }
            }
        }
    }

    if (tablero.estaVacio()) {
        for (size_t p = 0; p < palabrasCandidatas.size(); ++p) {
            const std::string& w = palabrasCandidatas[p];
            int largo = static_cast<int>(w.size());
            for (int offset = 0; offset < largo; ++offset) {
                int colIni = 4 - offset;
                if (colIni >= 0 && colIni + largo <= TableroScrabble::DIMENSION) {
                    candidatas.push_back(JugadaScrabble(4, colIni, 'H', w));
                }
            }
        }
        return;
    }

    for (int f = 0; f < TableroScrabble::DIMENSION; ++f) {
        for (int c = 0; c < TableroScrabble::DIMENSION; ++c) {
            char ancla = tablero.obtenerLetra(f, c);
            if (ancla == '.') continue;

            for (size_t p = 0; p < palabrasCandidatas.size(); ++p) {
                const std::string& w = palabrasCandidatas[p];
                for (size_t pos = 0; pos < w.size(); ++pos) {
                    if (w[pos] != ancla) continue;

                    int cIniH = c - static_cast<int>(pos);
                    if (cIniH >= 0 && cIniH + static_cast<int>(w.size()) <= TableroScrabble::DIMENSION) {
                        candidatas.push_back(JugadaScrabble(f, cIniH, 'H', w));
                    }

                    int fIniV = f - static_cast<int>(pos);
                    if (fIniV >= 0 && fIniV + static_cast<int>(w.size()) <= TableroScrabble::DIMENSION) {
                        candidatas.push_back(JugadaScrabble(fIniV, c, 'V', w));
                    }
                }
            }
        }
    }
}

int Scrabble::procesarTurnoBot(int indiceJugador) {
    ManoScrabble& mano = manos[static_cast<size_t>(indiceJugador)];
    const std::string& aliasBot = jugadores[static_cast<size_t>(indiceJugador)]->getAlias();

    std::cout << "\nTurno de " << aliasBot << " [BOT] analizando tablero...\n";

    std::vector<JugadaScrabble> candidatas;
    generarJugadasBot(indiceJugador, candidatas);

    JugadaScrabble mejorJugada;
    int mejorPuntaje = -1;

    for (size_t i = 0; i < candidatas.size(); ++i) {
        ResultadoEvaluacionJugada eval = tablero.evaluarJugada(candidatas[i], *diccionario);
        if (!eval.valida) {
            continue;
        }
        if (!mano.puedeFormarSubconjunto(eval.letrasRequeridasDeMano)) {
            continue;
        }
        if (eval.puntajeTotal > mejorPuntaje) {
            mejorPuntaje = eval.puntajeTotal;
            mejorJugada = candidatas[i];
        }
    }

    if (mejorPuntaje > 0) {
        std::string err;
        if (intentarColocarPalabra(indiceJugador, mejorJugada, err)) {
            Consola::imprimirMensaje(ultimoEvento);
            Consola::pausar();
            return 1;
        }
    }

    // Seccion 4.2 & 7: El bot respeta la prohibicion de cambiar fichas y pasa su turno
    pasesConsecutivos += 1;
    ultimoEvento = aliasBot + " paso su turno.";
    Consola::imprimirMensaje(ultimoEvento);
    Consola::pausar();
    return 1;
}

void Scrabble::finalizarPartida(const std::string& motivo) {
    jugadoresEmpatados.assign(jugadores.size(), false);
    puntosObtenidosPartida.assign(jugadores.size(), 0);
    puntosDescontadosPartida.assign(jugadores.size(), 0);

    // Seccion 4.4: Descontar puntos de letras restantes sin transferirlos y permitiendo negativos
    for (size_t j = 0; j < manos.size(); ++j) {
        int obtenidos = jugadores[j]->getPuntaje();
        int descuento = manos[j].puntosTotales();
        int finalPuntaje = obtenidos - descuento;

        puntosObtenidosPartida[j] = obtenidos;
        puntosDescontadosPartida[j] = descuento;
        jugadores[j]->setPuntaje(finalPuntaje);
    }

    int maxPuntaje = -1000000;
    int conteoMax = 0;
    int candidatoGanador = -1;

    for (size_t j = 0; j < jugadores.size(); ++j) {
        int pts = jugadores[j]->getPuntaje();
        if (pts > maxPuntaje) {
            maxPuntaje = pts;
            candidatoGanador = static_cast<int>(j);
            conteoMax = 1;
        } else if (pts == maxPuntaje) {
            conteoMax += 1;
        }
    }

    if (conteoMax > 1) {
        indiceGanador = -1;
        for (size_t j = 0; j < jugadores.size(); ++j) {
            if (jugadores[j]->getPuntaje() == maxPuntaje) {
                jugadoresEmpatados[j] = true;
            }
        }
    } else {
        indiceGanador = candidatoGanador;
    }

    motivoFinalizacion = motivo;
    estado = EstadoPartida::FINALIZADA;
}

bool Scrabble::verificarFinPartida() {
    // 1. Bolsa vacia y un jugador agota todas sus fichas
    if (bolsa.estaVacia()) {
        for (size_t j = 0; j < manos.size(); ++j) {
            if (manos[j].estaVacia()) {
                std::ostringstream oss;
                oss << jugadores[j]->getAlias()
                    << " agoto todas sus fichas con la bolsa vacia.";
                finalizarPartida(oss.str());
                return true;
            }
        }
    }

    // 2. Seccion 4.4: Todos los participantes pasan consecutivamente (1 ronda completa)
    if (pasesConsecutivos >= static_cast<int>(jugadores.size())) {
        finalizarPartida(
            "Todos los participantes pasaron consecutivamente."
        );
        return true;
    }

    return false;
}

bool Scrabble::ejecutarTurno() {
    if (estado != EstadoPartida::EN_CURSO) {
        return false;
    }

    Jugador* actual = jugadores[static_cast<size_t>(indiceTurnoActual)];
    int res = actual->decidirTurnoScrabble(*this, indiceTurnoActual);

    if (res == 0) {
        pausarPartida();
        return false;
    }

    if (verificarFinPartida()) {
        return false;
    }

    avanzarTurno();
    return true;
}

ResultadoPartida Scrabble::obtenerResultado() const {
    ResultadoPartida res;
    res.tipoJuego = TipoJuego::SCRABBLE;
    res.motivoFin = motivoFinalizacion;

    for (size_t i = 0; i < jugadores.size(); ++i) {
        bool esGanador = (static_cast<int>(i) == indiceGanador);
        bool esEmpate = (i < jugadoresEmpatados.size()) ? jugadoresEmpatados[i] : false;
        int obt = (i < puntosObtenidosPartida.size())
                      ? puntosObtenidosPartida[i]
                      : jugadores[i]->getPuntaje();
        int desc = (i < puntosDescontadosPartida.size()) ? puntosDescontadosPartida[i] : 0;

        res.resultados.push_back(
            ResultadoJugador(
                jugadores[i]->getAlias(),
                jugadores[i]->getTipo(),
                jugadores[i]->getPuntaje(),
                esGanador,
                esEmpate,
                obt,
                desc
            )
        );
    }
    return res;
}

std::string Scrabble::serializar() const {
    std::ostringstream oss;
    oss << "TURNO|" << indiceTurnoActual << "|" << numeroTurno << "|" << pasesConsecutivos << "\n";
    oss << tablero.serializar();
    oss << "BOLSA|" << bolsa.serializar() << "\n";
    for (size_t j = 0; j < manos.size(); ++j) {
        oss << "ATRIL|" << j << "|" << manos[j].serializar() << "\n";
    }
    return oss.str();
}

bool Scrabble::deserializar(const std::vector<std::string>& lineas,
                            const std::vector<Jugador*>& participantes,
                            std::string& mensajeError) {
    if (diccionario == nullptr || diccionario->estaVacio()) {
        mensajeError = "El diccionario de Scrabble no esta cargado.";
        return false;
    }
    if (participantes.size() < 2 || participantes.size() > 4) {
        mensajeError = "Numero invalido de participantes para Scrabble.";
        return false;
    }

    size_t esperadas = 1 + static_cast<size_t>(TableroScrabble::DIMENSION) + 1 + participantes.size();
    if (lineas.size() != esperadas) {
        mensajeError = "Estructura de estado de Scrabble incompleta o corrupta.";
        return false;
    }

    std::vector<std::string> tTurno = Consola::dividir(lineas[0], '|');
    if (tTurno.size() != 4 || tTurno[0] != "TURNO") {
        mensajeError = "Cabecera de turno invalida en Scrabble.";
        return false;
    }

    int turnoAct = 0;
    int numTurno = 0;
    int pases = 0;
    if (!Consola::esEnteroValido(tTurno[1], turnoAct) ||
        !Consola::esEnteroValido(tTurno[2], numTurno) ||
        !Consola::esEnteroValido(tTurno[3], pases)) {
        mensajeError = "Valores numericos invalidos en el turno de Scrabble.";
        return false;
    }

    if (turnoAct < 0 || turnoAct >= static_cast<int>(participantes.size()) ||
        numTurno < 1 || pases < 0 || pases >= static_cast<int>(participantes.size())) {
        mensajeError = "Indices de turno fuera de rango en Scrabble.";
        return false;
    }

    std::vector<std::string> filasTablero;
    for (int f = 0; f < TableroScrabble::DIMENSION; ++f) {
        filasTablero.push_back(lineas[1 + static_cast<size_t>(f)]);
    }
    TableroScrabble tableroCargado;
    if (!tableroCargado.deserializar(filasTablero)) {
        mensajeError = "Matriz del tablero de Scrabble corrupta o topologicamente invalida.";
        return false;
    }

    size_t idxBolsa = 1 + static_cast<size_t>(TableroScrabble::DIMENSION);
    std::vector<std::string> tBolsa = Consola::dividir(lineas[idxBolsa], '|');
    if (tBolsa.size() != 2 || tBolsa[0] != "BOLSA") {
        mensajeError = "Registro de bolsa invalido en Scrabble.";
        return false;
    }
    BolsaScrabble bolsaCargada;
    if (!bolsaCargada.deserializar(tBolsa[1])) {
        mensajeError = "Fichas invalidas en la bolsa de Scrabble.";
        return false;
    }

    std::vector<ManoScrabble> manosCargadas(participantes.size());
    for (size_t j = 0; j < participantes.size(); ++j) {
        std::vector<std::string> tAtril = Consola::dividir(lineas[idxBolsa + 1 + j], '|');
        int idxLeido = -1;
        if (tAtril.size() != 3 || tAtril[0] != "ATRIL" ||
            !Consola::esEnteroValido(tAtril[1], idxLeido) ||
            idxLeido != static_cast<int>(j)) {
            mensajeError = "Registro de atril corrupto en Scrabble.";
            return false;
        }
        if (!manosCargadas[j].deserializar(tAtril[2])) {
            mensajeError = "Fichas invalidas en el atril de un jugador.";
            return false;
        }
    }

    int fichasEnTablero = 0;
    for (int f = 0; f < TableroScrabble::DIMENSION; ++f) {
        for (int c = 0; c < TableroScrabble::DIMENSION; ++c) {
            if (tableroCargado.tieneFicha(f, c)) {
                fichasEnTablero += 1;
            }
        }
    }

    int fichasEnAtriles = 0;
    for (size_t j = 0; j < manosCargadas.size(); ++j) {
        fichasEnAtriles += static_cast<int>(manosCargadas[j].cantidad());
    }

    int totalConservado = fichasEnTablero + static_cast<int>(bolsaCargada.cantidad()) + fichasEnAtriles;
    if (totalConservado != 96) {
        mensajeError = "Integridad violada: la suma de fichas en tablero, bolsa y atriles no es 96.";
        return false;
    }

    limpiarJugadores();
    jugadores = participantes;
    tablero = tableroCargado;
    bolsa = bolsaCargada;
    manos = manosCargadas;
    jugadoresEmpatados.assign(jugadores.size(), false);
    puntosObtenidosPartida.assign(jugadores.size(), 0);
    puntosDescontadosPartida.assign(jugadores.size(), 0);
    indiceTurnoActual = turnoAct;
    numeroTurno = numTurno;
    pasesConsecutivos = pases;
    indiceGanador = -1;
    estado = EstadoPartida::EN_CURSO;
    ultimoEvento = "Partida de Scrabble reanudada desde archivo guardado.";
    return true;
}



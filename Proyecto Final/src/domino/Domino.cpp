#include "Domino.h"
#include "../nucleo/Consola.h"
#include <iostream>
#include <sstream>
#include <iomanip>

Domino::Domino()
    : Juego(TipoJuego::DOMINO),
      pasesConsecutivos(0),
      indiceGanadorRonda(-1),
      cierrePorBloqueo(false),
      fichaAperturaObligatoria(0, 0),
      tieneFichaAperturaObligatoria(false),
      ultimoEvento("Partida iniciada.") {}

Domino::~Domino() {}

void Domino::determinarJugadorInicial() {
    int mejorJugador = 0;
    int mejorDoble = -1;

    // 1. Buscar el doble mas alto repartido (6|6 hasta 0|0)
    for (size_t j = 0; j < manos.size(); ++j) {
        const std::vector<FichaDomino>& fichas = manos[j].obtenerTodas();
        for (size_t f = 0; f < fichas.size(); ++f) {
            if (fichas[f].esDoble() && fichas[f].getIzquierdo() > mejorDoble) {
                mejorDoble = fichas[f].getIzquierdo();
                mejorJugador = static_cast<int>(j);
            }
        }
    }

    if (mejorDoble != -1) {
        indiceTurnoActual = mejorJugador;
        fichaAperturaObligatoria = FichaDomino(mejorDoble, mejorDoble);
        tieneFichaAperturaObligatoria = true;
        std::ostringstream oss;
        oss << "Inicia " << jugadores[static_cast<size_t>(mejorJugador)]->getNombreVisible()
            << " y DEBE colocar el doble " << fichaAperturaObligatoria.aTexto() << ".";
        ultimoEvento = oss.str();
        return;
    }

    // 2. Si nadie tiene dobles, inicia quien tenga la ficha de mayor suma.
    // En caso de igualdad de suma, tiene prioridad la ficha con mayor valor individual.
    int mayorSuma = -1;
    int mayorIndividual = -1;
    FichaDomino mejorFicha(0, 0);

    for (size_t j = 0; j < manos.size(); ++j) {
        const std::vector<FichaDomino>& fichas = manos[j].obtenerTodas();
        for (size_t f = 0; f < fichas.size(); ++f) {
            int suma = fichas[f].sumaPuntos();
            int ind = fichas[f].maxValor();
            if (suma > mayorSuma || (suma == mayorSuma && ind > mayorIndividual)) {
                mayorSuma = suma;
                mayorIndividual = ind;
                mejorJugador = static_cast<int>(j);
                mejorFicha = fichas[f];
            }
        }
    }

    indiceTurnoActual = mejorJugador;
    fichaAperturaObligatoria = mejorFicha;
    tieneFichaAperturaObligatoria = true;

    std::ostringstream oss;
    oss << "Nadie recibio dobles. Inicia "
        << jugadores[static_cast<size_t>(mejorJugador)]->getNombreVisible()
        << " y DEBE colocar " << fichaAperturaObligatoria.aTexto()
        << " (suma " << mayorSuma << ", mayor valor individual " << mayorIndividual << ").";
    ultimoEvento = oss.str();
}

bool Domino::iniciarNuevaPartida(const std::vector<Jugador*>& participantes) {
    if (participantes.size() < 2 || participantes.size() > 4) {
        return false;
    }

    limpiarJugadores();
    jugadores = participantes;

    mesa.limpiar();
    reserva.inicializarJuegoCompleto();
    reserva.barajar();

    manos.clear();
    manos.resize(jugadores.size());
    jugadoresEmpatados.assign(jugadores.size(), false);

    // Reparto oficial: 5 fichas por jugador
    for (int ronda = 0; ronda < 5; ++ronda) {
        for (size_t j = 0; j < jugadores.size(); ++j) {
            FichaDomino robada;
            if (!reserva.robarFicha(robada)) {
                return false;
            }
            manos[j].agregarFicha(robada);
        }
    }

    for (size_t j = 0; j < jugadores.size(); ++j) {
        jugadores[j]->setPuntaje(0);
    }

    pasesConsecutivos = 0;
    indiceGanadorRonda = -1;
    cierrePorBloqueo = false;
    numeroTurno = 1;
    estado = EstadoPartida::EN_CURSO;

    determinarJugadorInicial();
    return true;
}

void Domino::mostrarEstado() const {
    Consola::imprimirTitulo("PARTIDA DE DOMINO (DOBLE SEIS CON ROBO)");
    std::cout << "Turno #" << numeroTurno
              << " | Fichas en reserva: " << reserva.cantidad()
              << " | Pases consecutivos: " << pasesConsecutivos
              << "/" << jugadores.size() << "\n";
    std::cout << "Ultimo suceso: " << ultimoEvento << "\n";
    Consola::imprimirSeparador();

    std::cout << "JUGADORES:\n";
    for (size_t i = 0; i < jugadores.size(); ++i) {
        bool esActual = (static_cast<int>(i) == indiceTurnoActual &&
                         estado == EstadoPartida::EN_CURSO);
        std::cout << (esActual ? " -> " : "    ")
                  << std::left << std::setw(18) << jugadores[i]->getNombreVisible()
                  << (jugadores[i]->esBot() ? "[BOT]    " : "[HUMANO] ")
                  << "Fichas en mano: " << manos[i].cantidad();
        if (estado == EstadoPartida::FINALIZADA) {
            std::cout << " | Restantes: " << manos[i].aTextoSimple()
                      << " (Suma: " << manos[i].puntosTotales() << " pts)";
        }
        std::cout << "\n";
    }

    Consola::imprimirSeparador();
    if (mesa.estaVacia()) {
        std::cout << "MESA: (Vacia";
        if (tieneFichaAperturaObligatoria) {
            std::cout << " - Apertura obligatoria con " << fichaAperturaObligatoria.aTexto();
        }
        std::cout << ")\n";
    } else {
        std::cout << "EXTREMO IZQ: [" << mesa.extremoIzquierdo()
                  << "]   <--->   EXTREMO DER: [" << mesa.extremoDerecho() << "]\n\n";
        std::cout << "CADENA EN MESA:\n" << mesa.aTexto() << "\n";
    }
    Consola::imprimirSeparador();
}

bool Domino::aplicarJugada(int indiceJugador, size_t indiceFicha, char lado) {
    ManoDomino& mano = manos[static_cast<size_t>(indiceJugador)];
    if (indiceFicha >= mano.cantidad()) {
        return false;
    }

    FichaDomino ficha = mano.obtenerFicha(indiceFicha);

    if (mesa.estaVacia()) {
        if (tieneFichaAperturaObligatoria && !(ficha == fichaAperturaObligatoria)) {
            return false;
        }
        if (!mesa.colocarDerecha(ficha)) {
            return false;
        }
        FichaDomino extraida;
        mano.extraerFicha(indiceFicha, extraida);
        tieneFichaAperturaObligatoria = false;
        pasesConsecutivos = 0;
        ultimoEvento = jugadores[static_cast<size_t>(indiceJugador)]->getNombreVisible() +
                       " abrio la mesa con " + extraida.aTexto() + ".";
        return true;
    }

    if (lado == 'I') {
        if (!mesa.puedeColocarIzquierda(ficha)) {
            return false;
        }
        FichaDomino extraida;
        mano.extraerFicha(indiceFicha, extraida);
        mesa.colocarIzquierda(extraida);
        pasesConsecutivos = 0;
        ultimoEvento = jugadores[static_cast<size_t>(indiceJugador)]->getNombreVisible() +
                       " coloco " + extraida.aTexto() + " por la IZQUIERDA.";
        return true;
    }

    if (lado == 'D') {
        if (!mesa.puedeColocarDerecha(ficha)) {
            return false;
        }
        FichaDomino extraida;
        mano.extraerFicha(indiceFicha, extraida);
        mesa.colocarDerecha(extraida);
        pasesConsecutivos = 0;
        ultimoEvento = jugadores[static_cast<size_t>(indiceJugador)]->getNombreVisible() +
                       " coloco " + extraida.aTexto() + " por la DERECHA.";
        return true;
    }

    return false;
}

int Domino::procesarTurnoHumano(int indiceJugador) {
    ManoDomino& mano = manos[static_cast<size_t>(indiceJugador)];
    std::cout << "\nTurno de " << jugadores[static_cast<size_t>(indiceJugador)]->getNombreVisible() << "\n";
    std::cout << "Tu mano: " << mano.aTextoNumerado() << "\n";
    std::vector<size_t> jugables = mano.obtenerIndicesJugables(
        mesa.extremoIzquierdo(), mesa.extremoDerecho(), mesa.estaVacia());
    std::cout << "JUGADAS VALIDAS DISPONIBLES:\n";
    if (jugables.empty()) {
        std::cout << "  No tienes fichas jugables. "
                  << (reserva.estaVacia() ? "La reserva esta vacia: puedes pasar." : "Debes robar de la reserva.") << "\n";
    } else {
        for (size_t k = 0; k < jugables.size(); ++k) {
            const FichaDomino& ficha = mano.obtenerFicha(jugables[k]);
            if (mesa.estaVacia() && tieneFichaAperturaObligatoria && !(ficha == fichaAperturaObligatoria)) continue;
            bool izq = mesa.estaVacia() ? true : mesa.puedeColocarIzquierda(ficha);
            bool der = mesa.estaVacia() ? true : mesa.puedeColocarDerecha(ficha);
            std::cout << "  Ficha " << (jugables[k] + 1) << " " << ficha.aTexto() << ": ";
            if (mesa.estaVacia()) std::cout << "apertura obligatoria";
            else if (izq && der) std::cout << "izquierda y derecha";
            else if (izq) std::cout << "izquierda";
            else if (der) std::cout << "derecha";
            std::cout << "\n";
        }
    }
    if (mesa.estaVacia() && tieneFichaAperturaObligatoria) {
        std::cout << "[REGLA DE APERTURA] Debe iniciar colocando obligatoriamente la ficha "
                  << fichaAperturaObligatoria.aTexto() << ".\n";
    }

    while (true) {
        bool tieneJugable = mano.tieneFichaJugable(
            mesa.extremoIzquierdo(), mesa.extremoDerecho(), mesa.estaVacia()
        );

        std::cout << "\nOpciones:\n";
        std::cout << "  1. Jugar una ficha\n";
        if (!tieneJugable && !reserva.estaVacia()) {
            std::cout << "  2. Robar ficha de la reserva (" << reserva.cantidad() << " disponibles)\n";
        } else if (!tieneJugable && reserva.estaVacia()) {
            std::cout << "  2. Pasar turno (sin fichas jugables y reserva vacia)\n";
        } else {
            std::cout << "  2. Robar / Pasar (solo permitido si no tienes jugada valida)\n";
        }
        std::cout << "  0. Pausar / Guardar / Salir de la partida\n";

        int opcion = Consola::leerEnteroEnRango("Seleccione una opcion: ", 0, 2);

        if (opcion == 0) {
            return 0;
        }

        if (opcion == 2) {
            if (tieneJugable) {
                Consola::imprimirError("Tienes al menos una ficha jugable. Debes jugarla.");
                continue;
            }

            if (!reserva.estaVacia()) {
                FichaDomino robada;
                reserva.robarFicha(robada);
                mano.agregarFicha(robada);
                Consola::imprimirMensaje("Robaste la ficha: " + robada.aTexto());
                std::cout << "Tu mano actualizada: " << mano.aTextoNumerado() << "\n";
                ultimoEvento = jugadores[static_cast<size_t>(indiceJugador)]->getNombreVisible() +
                               " robo una ficha de la reserva.";
                continue;
            } else {
                pasesConsecutivos += 1;
                ultimoEvento = jugadores[static_cast<size_t>(indiceJugador)]->getNombreVisible() +
                               " paso su turno (sin jugadas ni reserva).";
                Consola::imprimirMensaje("Has pasado tu turno.");
                return 1;
            }
        }

        if (opcion == 1) {
            if (!tieneJugable) {
                Consola::imprimirError("No tienes fichas jugables. Debes robar o pasar.");
                continue;
            }

            int numFicha = Consola::leerEnteroEnRango(
                "Ingrese el numero de ficha a jugar (0 para cancelar): ",
                0,
                static_cast<int>(mano.cantidad())
            );
            if (numFicha == 0) {
                continue;
            }

            size_t idx = static_cast<size_t>(numFicha - 1);
            FichaDomino seleccionada = mano.obtenerFicha(idx);

            if (mesa.estaVacia()) {
                if (tieneFichaAperturaObligatoria && !(seleccionada == fichaAperturaObligatoria)) {
                    Consola::imprimirError(
                        "Por regla 3.3, debe abrir obligatoriamente con la ficha " +
                        fichaAperturaObligatoria.aTexto() + "."
                    );
                    continue;
                }
                if (aplicarJugada(indiceJugador, idx, 'D')) {
                    return 1;
                }
                Consola::imprimirError("No se pudo jugar esa ficha.");
                continue;
            }

            bool puedeIzq = mesa.puedeColocarIzquierda(seleccionada);
            bool puedeDer = mesa.puedeColocarDerecha(seleccionada);

            if (!puedeIzq && !puedeDer) {
                Consola::imprimirError("La ficha " + seleccionada.aTexto() +
                                       " no encaja en ningun extremo.");
                continue;
            }

            char lado = 'D';
            if (puedeIzq && puedeDer && mesa.extremoIzquierdo() != mesa.extremoDerecho()) {
                while (true) {
                    std::string resp = Consola::aMayusculas(
                        Consola::leerCadenaNoVacia(
                            "Encaja en ambos extremos. Colocar a Izquierda (I) o Derecha (D)? "
                        )
                    );
                    if (resp == "I" || resp == "D") {
                        lado = resp[0];
                        break;
                    }
                    Consola::imprimirError("Responda con I o D.");
                }
            } else if (puedeIzq) {
                lado = 'I';
            } else {
                lado = 'D';
            }

            if (aplicarJugada(indiceJugador, idx, lado)) {
                return 1;
            }
            Consola::imprimirError("Movimiento invalido.");
        }
    }
}

int Domino::procesarTurnoBot(int indiceJugador) {
    ManoDomino& mano = manos[static_cast<size_t>(indiceJugador)];
    const std::string& aliasBot = jugadores[static_cast<size_t>(indiceJugador)]->getNombreVisible();

    std::cout << "\nTurno de " << aliasBot << " [BOT]...\n";

    // Respetar estrictamente la ficha de apertura obligatoria en el primer turno
    if (mesa.estaVacia() && tieneFichaAperturaObligatoria) {
        const std::vector<FichaDomino>& fichasMano = mano.obtenerTodas();
        for (size_t i = 0; i < fichasMano.size(); ++i) {
            if (fichasMano[i] == fichaAperturaObligatoria) {
                aplicarJugada(indiceJugador, i, 'D');
                Consola::imprimirMensaje(ultimoEvento);
                Consola::pausar();
                return 1;
            }
        }
    }

    int fichasRobadas = 0;
    while (!mano.tieneFichaJugable(
               mesa.extremoIzquierdo(), mesa.extremoDerecho(), mesa.estaVacia()) &&
           !reserva.estaVacia()) {
        FichaDomino robada;
        reserva.robarFicha(robada);
        mano.agregarFicha(robada);
        fichasRobadas += 1;
    }

    if (fichasRobadas > 0) {
        std::ostringstream oss;
        oss << aliasBot << " robo " << fichasRobadas << " ficha(s) de la reserva.";
        Consola::imprimirMensaje(oss.str());
    }

    std::vector<size_t> jugables = mano.obtenerIndicesJugables(
        mesa.extremoIzquierdo(), mesa.extremoDerecho(), mesa.estaVacia()
    );

    if (jugables.empty()) {
        pasesConsecutivos += 1;
        ultimoEvento = aliasBot + " paso su turno (sin fichas jugables ni reserva).";
        Consola::imprimirMensaje(ultimoEvento);
        Consola::pausar();
        return 1;
    }

    size_t mejorIndice = jugables[0];
    char mejorLado = 'D';
    int mejorPuntuacion = -100000;

    for (size_t k = 0; k < jugables.size(); ++k) {
        size_t idx = jugables[k];
        FichaDomino f = mano.obtenerFicha(idx);

        std::vector<char> ladosPosibles;
        if (mesa.estaVacia()) {
            ladosPosibles.push_back('D');
        } else {
            if (mesa.puedeColocarIzquierda(f)) ladosPosibles.push_back('I');
            if (mesa.puedeColocarDerecha(f)) ladosPosibles.push_back('D');
        }

        for (size_t l = 0; l < ladosPosibles.size(); ++l) {
            char lado = ladosPosibles[l];
            int score = 0;

            score += f.sumaPuntos() * 10;
            if (f.esDoble()) {
                score += 25;
            }

            int nuevoExtremo = f.getDerecho();
            if (!mesa.estaVacia()) {
                if (lado == 'I') {
                    nuevoExtremo = (f.getDerecho() == mesa.extremoIzquierdo())
                                       ? f.getIzquierdo()
                                       : f.getDerecho();
                } else {
                    nuevoExtremo = (f.getIzquierdo() == mesa.extremoDerecho())
                                       ? f.getDerecho()
                                       : f.getIzquierdo();
                }
            }

            int copiasEnMano = 0;
            const std::vector<FichaDomino>& todas = mano.obtenerTodas();
            for (size_t m = 0; m < todas.size(); ++m) {
                if (m != idx && todas[m].contieneValor(nuevoExtremo)) {
                    copiasEnMano += 1;
                }
            }
            score += copiasEnMano * 12;
            score += mesa.contarAparicionesNumero(nuevoExtremo) * 4;

            if (score > mejorPuntuacion) {
                mejorPuntuacion = score;
                mejorIndice = idx;
                mejorLado = lado;
            }
        }
    }

    aplicarJugada(indiceJugador, mejorIndice, mejorLado);
    Consola::imprimirMensaje(ultimoEvento);
    Consola::pausar();
    return 1;
}

void Domino::finalizarPartidaPorDomino(int indiceGanador) {
    indiceGanadorRonda = indiceGanador;
    cierrePorBloqueo = false;
    jugadoresEmpatados.assign(jugadores.size(), false);

    int puntosGanados = 0;
    for (size_t j = 0; j < manos.size(); ++j) {
        if (static_cast<int>(j) != indiceGanador) {
            puntosGanados += manos[j].puntosTotales();
        }
    }

    for (size_t j = 0; j < jugadores.size(); ++j) {
        if (static_cast<int>(j) == indiceGanador) {
            jugadores[j]->setPuntaje(puntosGanados);
        } else {
            jugadores[j]->setPuntaje(0);
        }
    }

    std::ostringstream oss;
    oss << jugadores[static_cast<size_t>(indiceGanador)]->getNombreVisible()
        << " agoto todas sus fichas (Domino) y suma " << puntosGanados << " puntos.";
    motivoFinalizacion = oss.str();
    estado = EstadoPartida::FINALIZADA;
}

void Domino::finalizarPartidaPorBloqueo() {
    cierrePorBloqueo = true;
    jugadoresEmpatados.assign(jugadores.size(), false);

    int menorPuntos = 1000000;
    int indiceMenor = 0;
    for (size_t j = 0; j < manos.size(); ++j) {
        int pts = manos[j].puntosTotales();
        if (pts < menorPuntos) {
            menorPuntos = pts;
            indiceMenor = static_cast<int>(j);
        }
    }

    int empatados = 0;
    for (size_t j = 0; j < manos.size(); ++j) {
        if (manos[j].puntosTotales() == menorPuntos) {
            empatados += 1;
        }
    }

    if (empatados > 1) {
        indiceGanadorRonda = -1;
        std::ostringstream listaEmpatados;
        bool primero = true;
        for (size_t j = 0; j < jugadores.size(); ++j) {
            jugadores[j]->setPuntaje(0);
            if (manos[j].puntosTotales() == menorPuntos) {
                jugadoresEmpatados[j] = true;
                if (!primero) listaEmpatados << ", ";
                listaEmpatados << jugadores[j]->getNombreVisible();
                primero = false;
            }
        }
        std::ostringstream oss;
        oss << "Juego cerrado por bloqueo con EMPATE entre: " << listaEmpatados.str()
            << " (" << menorPuntos << " pts en mano).";
        motivoFinalizacion = oss.str();
    } else {
        indiceGanadorRonda = indiceMenor;
        int puntosGanados = 0;
        for (size_t j = 0; j < manos.size(); ++j) {
            if (static_cast<int>(j) != indiceMenor) {
                puntosGanados += manos[j].puntosTotales();
            }
        }
        for (size_t j = 0; j < jugadores.size(); ++j) {
            if (static_cast<int>(j) == indiceMenor) {
                jugadores[j]->setPuntaje(puntosGanados);
            } else {
                jugadores[j]->setPuntaje(0);
            }
        }
        std::ostringstream oss;
        oss << "Juego cerrado por bloqueo. Gana "
            << jugadores[static_cast<size_t>(indiceMenor)]->getNombreVisible()
            << " con " << menorPuntos << " pts en mano (suma "
            << puntosGanados << " pts).";
        motivoFinalizacion = oss.str();
    }

    estado = EstadoPartida::FINALIZADA;
}

bool Domino::verificarFinPartida() {
    for (size_t j = 0; j < manos.size(); ++j) {
        if (manos[j].estaVacia()) {
            finalizarPartidaPorDomino(static_cast<int>(j));
            return true;
        }
    }

    if (reserva.estaVacia() &&
        pasesConsecutivos >= static_cast<int>(jugadores.size())) {
        finalizarPartidaPorBloqueo();
        return true;
    }

    return false;
}

bool Domino::ejecutarTurno() {
    if (estado != EstadoPartida::EN_CURSO) {
        return false;
    }

    Jugador* actual = jugadores[static_cast<size_t>(indiceTurnoActual)];
    int resultadoTurno = actual->decidirTurnoDomino(*this, indiceTurnoActual);

    if (resultadoTurno == 0) {
        pausarPartida();
        return false;
    }

    if (verificarFinPartida()) {
        return false;
    }

    avanzarTurno();
    return true;
}

ResultadoPartida Domino::obtenerResultado() const {
    ResultadoPartida res;
    res.tipoJuego = TipoJuego::DOMINO;
    res.motivoFin = motivoFinalizacion;

    for (size_t i = 0; i < jugadores.size(); ++i) {
        bool esGanador = (static_cast<int>(i) == indiceGanadorRonda);
        bool esEmpate = (i < jugadoresEmpatados.size()) ? jugadoresEmpatados[i] : false;
        res.resultados.push_back(
            ResultadoJugador(
                jugadores[i]->getAlias(),
                jugadores[i]->getTipo(),
                jugadores[i]->getPuntaje(),
                esGanador,
                esEmpate
            )
        );
    }
    return res;
}

bool Domino::verificarConjuntoCompleto28Fichas() const {
    bool vista[7][7];
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            vista[i][j] = false;
        }
    }

    int totalContadas = 0;
    auto registrar = [&](const FichaDomino& f) -> bool {
        if (!f.esValida()) {
            return false;
        }
        int a = f.getIzquierdo();
        int b = f.getDerecho();
        if (a > b) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        if (vista[a][b]) {
            return false;
        }
        vista[a][b] = true;
        totalContadas += 1;
        return true;
    };

    const std::deque<FichaDomino>& enMesa = mesa.obtenerFichas();
    for (size_t i = 0; i < enMesa.size(); ++i) {
        if (!registrar(enMesa[i])) return false;
    }

    const std::vector<FichaDomino>& enReserva = reserva.obtenerFichas();
    for (size_t i = 0; i < enReserva.size(); ++i) {
        if (!registrar(enReserva[i])) return false;
    }

    for (size_t j = 0; j < manos.size(); ++j) {
        const std::vector<FichaDomino>& enMano = manos[j].obtenerTodas();
        for (size_t i = 0; i < enMano.size(); ++i) {
            if (!registrar(enMano[i])) return false;
        }
    }

    return totalContadas == 28;
}

std::string Domino::serializar() const {
    std::ostringstream oss;
    oss << "TURNO|" << indiceTurnoActual << "|" << numeroTurno << "|" << pasesConsecutivos << "\n";
    oss << "MESA|" << mesa.serializar() << "\n";
    oss << "RESERVA|" << reserva.serializar() << "\n";
    for (size_t j = 0; j < manos.size(); ++j) {
        oss << "MANO|" << j << "|" << manos[j].serializar() << "\n";
    }
    return oss.str();
}

bool Domino::deserializar(const std::vector<std::string>& lineas,
                          const std::vector<Jugador*>& participantes,
                          std::string& mensajeError) {
    if (participantes.size() < 2 || participantes.size() > 4) {
        mensajeError = "Numero invalido de participantes para Domino.";
        return false;
    }

    if (lineas.size() != 3 + participantes.size()) {
        mensajeError = "Estructura de estado de Domino incompleta o corrupta.";
        return false;
    }

    std::vector<std::string> tTurno = Consola::dividir(lineas[0], '|');
    if (tTurno.size() != 4 || tTurno[0] != "TURNO") {
        mensajeError = "Cabecera de turno invalida en Domino.";
        return false;
    }

    int turnoAct = 0;
    int numTurno = 0;
    int pases = 0;
    if (!Consola::esEnteroValido(tTurno[1], turnoAct) ||
        !Consola::esEnteroValido(tTurno[2], numTurno) ||
        !Consola::esEnteroValido(tTurno[3], pases)) {
        mensajeError = "Valores numericos invalidos en el turno de Domino.";
        return false;
    }

    if (turnoAct < 0 || turnoAct >= static_cast<int>(participantes.size()) ||
        numTurno < 1 || pases < 0 || pases >= static_cast<int>(participantes.size())) {
        mensajeError = "Indices de turno fuera de rango en Domino.";
        return false;
    }

    std::vector<std::string> tMesa = Consola::dividir(lineas[1], '|');
    if (tMesa.size() != 2 || tMesa[0] != "MESA") {
        mensajeError = "Registro de mesa invalido en Domino.";
        return false;
    }
    CadenaDomino mesaCargada;
    if (!mesaCargada.deserializar(tMesa[1])) {
        mensajeError = "La cadena de fichas de la mesa es invalida o no encaja.";
        return false;
    }

    std::vector<std::string> tReserva = Consola::dividir(lineas[2], '|');
    if (tReserva.size() != 2 || tReserva[0] != "RESERVA") {
        mensajeError = "Registro de reserva invalido en Domino.";
        return false;
    }
    ReservaDomino reservaCargada;
    if (!reservaCargada.deserializar(tReserva[1])) {
        mensajeError = "Fichas invalidas en la reserva de Domino.";
        return false;
    }

    // Bajo la regla 3.8, no pueden existir pases consecutivos si la reserva aun tiene fichas
    if (!reservaCargada.estaVacia() && pases > 0) {
        mensajeError = "Inconsistencia: existen pases consecutivos con reserva no vacia.";
        return false;
    }

    std::vector<ManoDomino> manosCargadas(participantes.size());
    for (size_t j = 0; j < participantes.size(); ++j) {
        std::vector<std::string> tMano = Consola::dividir(lineas[3 + j], '|');
        int idxLeido = -1;
        if (tMano.size() != 3 || tMano[0] != "MANO" ||
            !Consola::esEnteroValido(tMano[1], idxLeido) ||
            idxLeido != static_cast<int>(j)) {
            mensajeError = "Registro de mano de jugador corrupto en Domino.";
            return false;
        }
        if (!manosCargadas[j].deserializar(tMano[2])) {
            mensajeError = "Fichas invalidas en la mano de un jugador.";
            return false;
        }
        if (manosCargadas[j].estaVacia()) {
            mensajeError = "Una partida guardada en curso no puede tener un jugador con 0 fichas.";
            return false;
        }
    }

    limpiarJugadores();
    jugadores = participantes;
    mesa = mesaCargada;
    reserva = reservaCargada;
    manos = manosCargadas;
    jugadoresEmpatados.assign(jugadores.size(), false);
    indiceTurnoActual = turnoAct;
    numeroTurno = numTurno;
    pasesConsecutivos = pases;
    indiceGanadorRonda = -1;
    cierrePorBloqueo = false;
    tieneFichaAperturaObligatoria = false;
    estado = EstadoPartida::EN_CURSO;
    ultimoEvento = "Partida reanudada desde archivo guardado.";

    if (!verificarConjuntoCompleto28Fichas()) {
        // La deserializacion fallida no transfiere la propiedad de participantes
        // al repositorio: solo se descartan las referencias, no los objetos.
        jugadores.clear();
        mesa.limpiar();
        reserva.limpiar();
        manos.clear();
        estado = EstadoPartida::NO_INICIADA;
        mensajeError = "Integridad violada: el conjunto total no corresponde exactamente a las 28 fichas unicas del domino.";
        return false;
    }

    // Si la partida fue guardada antes del primer movimiento con mesa vacia, recalcular apertura
    if (mesa.estaVacia()) {
        determinarJugadorInicial();
        indiceTurnoActual = turnoAct;
    }

    return true;
}

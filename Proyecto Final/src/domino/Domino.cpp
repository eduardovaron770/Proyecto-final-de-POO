#include "Domino.h"

#include <chrono>
#include <random>

#include "../juegos/Jugador.h"
#include "../nucleo/Consola.h"
#include "../persistencia/GestorArchivos.h"

using namespace std;

namespace {

// random_device puede ser determinista en MinGW antiguos: se combina con el reloj.
mt19937 crearGenerador() {
    random_device dispositivo;
    unsigned int tiempo = static_cast<unsigned int>(
        chrono::steady_clock::now().time_since_epoch().count());
    seed_seq semilla{dispositivo(), dispositivo(), tiempo};
    return mt19937(semilla);
}

string unirFichas(const vector<FichaDomino>& fichas) {
    if (fichas.empty()) {
        return "-";
    }
    string texto;
    for (size_t i = 0; i < fichas.size(); ++i) {
        if (i > 0) {
            texto += ",";
        }
        texto += fichas[i].aTexto();
    }
    return texto;
}

string unirFichas(const deque<FichaDomino>& fichas) {
    return unirFichas(vector<FichaDomino>(fichas.begin(), fichas.end()));
}

// "-" representa una lista vacia.
bool parsearFichas(const string& texto, vector<FichaDomino>& salida) {
    salida.clear();
    if (texto == "-") {
        return true;
    }
    const vector<string> partes = GestorArchivos::dividir(texto, ',');
    for (size_t i = 0; i < partes.size(); ++i) {
        FichaDomino ficha;
        if (!FichaDomino::desdeTexto(partes[i], ficha)) {
            return false;
        }
        salida.push_back(ficha);
    }
    return true;
}

// Cadena en lineas de hasta 10 fichas para que no se desborde la consola.
vector<string> formatearCadena(const CadenaDomino& cadena) {
    vector<string> lineas;
    if (cadena.isVacia()) {
        lineas.push_back("(vacia)");
        return lineas;
    }
    const vector<FichaDomino>& fichas = cadena.getFichas();
    string actual;
    for (size_t i = 0; i < fichas.size(); ++i) {
        actual += fichas[i].aTextoVisible();
        if ((i + 1) % 10 == 0 || i + 1 == fichas.size()) {
            lineas.push_back(actual);
            actual.clear();
        }
    }
    return lineas;
}

string nombreExtremo(Extremo extremo) {
    return extremo == Extremo::IZQUIERDO ? "izquierdo" : "derecho";
}

}  // namespace

Domino::Domino() : Juego(), cadena_(), reserva_(), manos_(), jugadasRecientes_(), resultado_() {}

Domino::~Domino() {}

TipoJuego Domino::getTipo() const {
    return TipoJuego::DOMINO;
}

string Domino::getNombre() const {
    return "Domino con robo de fichas";
}

string Domino::getInstrucciones() const {
    return "DOMINO CON ROBO DE FICHAS (doble seis, 2 a 4 jugadores)\n"
           "- Cada jugador recibe " + to_string(FICHAS_INICIALES) +
           " fichas; el resto forma la reserva.\n"
           "- Abre quien tenga el doble mas alto; si nadie tiene dobles, la ficha de mayor\n"
           "  suma (desempate: mayor valor individual). Esa ficha se coloca automaticamente.\n"
           "- En su turno debe colocar una ficha en un extremo libre si puede (puede invertirla).\n"
           "- Si no puede, roba de la reserva de una en una hasta tener una ficha jugable, y la\n"
           "  juega en ese mismo turno. Solo pasa si no tiene jugada y la reserva esta vacia.\n"
           "- Gana quien se quede sin fichas. Si todos pasan seguidos (partida bloqueada), gana\n"
           "  quien tenga la menor suma de puntos en la mano; si hay igualdad, hay empate.";
}

// ---------------------------------------------------------------- inicio de partida

void Domino::seleccionarApertura(size_t& asiento, size_t& indiceFicha) const {
    asiento = 0;
    indiceFicha = 0;
    bool hayDoble = false;
    int mejorDoble = -1;
    for (size_t a = 0; a < manos_.size(); ++a) {
        for (size_t i = 0; i < manos_[a].getTamano(); ++i) {
            const FichaDomino& ficha = manos_[a].getFicha(i);
            if (ficha.isDoble() && ficha.getIzquierda() > mejorDoble) {
                mejorDoble = ficha.getIzquierda();
                asiento = a;
                indiceFicha = i;
                hayDoble = true;
            }
        }
    }
    if (hayDoble) {
        return;
    }
    // Sin dobles: mayor suma; desempate por mayor valor individual (no queda empate residual).
    int mejorSuma = -1;
    int mejorMayor = -1;
    for (size_t a = 0; a < manos_.size(); ++a) {
        for (size_t i = 0; i < manos_[a].getTamano(); ++i) {
            const FichaDomino& ficha = manos_[a].getFicha(i);
            const int suma = ficha.getSuma();
            const int mayor = ficha.getMayorValor();
            if (suma > mejorSuma || (suma == mejorSuma && mayor > mejorMayor)) {
                mejorSuma = suma;
                mejorMayor = mayor;
                asiento = a;
                indiceFicha = i;
            }
        }
    }
}

void Domino::iniciarPartida(Consola& consola) {
    const size_t cantidad = getCantidadJugadores();
    cadena_ = CadenaDomino();
    reserva_ = ReservaDomino();
    manos_.assign(cantidad, ManoDomino());
    jugadasRecientes_.clear();
    resultado_ = ResultadoPartida();
    setTerminada(false);
    setPasesConsecutivos(0);

    if (cantidad < MIN_JUGADORES || cantidad > MAX_JUGADORES) {
        consola.escribirLinea("No se puede repartir: se requieren de " +
                              to_string(MIN_JUGADORES) + " a " + to_string(MAX_JUGADORES) +
                              " jugadores.");
        return;
    }

    mt19937 generador = crearGenerador();
    reserva_.llenarCompleta();
    reserva_.mezclar(generador);
    for (int ronda = 0; ronda < FICHAS_INICIALES; ++ronda) {
        for (size_t asiento = 0; asiento < cantidad; ++asiento) {
            FichaDomino ficha;
            if (reserva_.tomar(ficha)) {
                manos_[asiento].agregar(ficha);
            }
        }
    }

    size_t asientoAbridor = 0;
    size_t indiceAbridor = 0;
    seleccionarApertura(asientoAbridor, indiceAbridor);
    FichaDomino apertura;
    manos_[asientoAbridor].quitar(indiceAbridor, apertura);
    cadena_.colocar(apertura, Extremo::DERECHO);

    const string anuncio = getJugadores()[asientoAbridor]->getNombre() + " abre la partida con " +
                           apertura.aTextoVisible() + ".";
    consola.escribirLinea(anuncio);
    registrarJugadaReciente(anuncio);

    setTurno((asientoAbridor + 1) % cantidad);
}

// ------------------------------------------------------------------------- turnos

vector<OpcionDomino> Domino::calcularOpciones(const ManoDomino& mano) const {
    vector<OpcionDomino> opciones;
    // Si ambos extremos valen lo mismo, un doble produce el mismo resultado en cualquiera:
    // se ofrece una sola opcion (la izquierda) para no duplicar jugadas equivalentes.
    const bool extremosIguales =
        !cadena_.isVacia() && cadena_.getExtremoIzquierdo() == cadena_.getExtremoDerecho();
    for (size_t i = 0; i < mano.getTamano(); ++i) {
        const FichaDomino& ficha = mano.getFicha(i);
        bool agregadaIzquierda = false;
        if (cadena_.puedeColocar(ficha, Extremo::IZQUIERDO)) {
            OpcionDomino opcion;
            opcion.indiceFicha = i;
            opcion.extremo = Extremo::IZQUIERDO;
            opciones.push_back(opcion);
            agregadaIzquierda = true;
        }
        const bool redundante = extremosIguales && ficha.isDoble() && agregadaIzquierda;
        if (!redundante && cadena_.puedeColocar(ficha, Extremo::DERECHO)) {
            OpcionDomino opcion;
            opcion.indiceFicha = i;
            opcion.extremo = Extremo::DERECHO;
            opciones.push_back(opcion);
        }
    }
    return opciones;
}

void Domino::registrarJugadaReciente(const string& texto) {
    jugadasRecientes_.push_back(texto);
    const size_t limite = getCantidadJugadores() > 0 ? getCantidadJugadores() : 1;
    while (jugadasRecientes_.size() > limite) {
        jugadasRecientes_.erase(jugadasRecientes_.begin());
    }
}

ResultadoTurno Domino::ejecutarAccion(Consola& consola) {
    ResultadoTurno resultadoTurno;

    if (consola.isEntradaCerrada()) {
        resultadoTurno.estado = ResultadoTurno::Estado::INTERRUMPIDA;
        resultadoTurno.mensaje = "Entrada cerrada: turno cancelado.";
        return resultadoTurno;
    }
    if (isTerminada()) {
        resultadoTurno.estado = ResultadoTurno::Estado::TERMINADA;
        return resultadoTurno;
    }
    Jugador* jugador = getJugadorActual();
    const size_t asiento = getTurno();
    if (jugador == nullptr || asiento >= manos_.size()) {
        resultadoTurno.estado = ResultadoTurno::Estado::INTERRUMPIDA;
        resultadoTurno.mensaje = "Estado de la partida invalido (la partida no fue iniciada).";
        return resultadoTurno;
    }

    ManoDomino& mano = manos_[asiento];
    vector<OpcionDomino> opciones = calcularOpciones(mano);

    // Regla 7: sin jugada valida, se roba de una en una hasta obtener una jugable o agotar la reserva.
    int robadas = 0;
    while (opciones.empty() && !reserva_.isVacia()) {
        FichaDomino robada;
        if (!reserva_.tomar(robada)) {
            break;
        }
        mano.agregar(robada);
        ++robadas;
        jugador->mostrarMensajePrivado(consola, "Robaste la ficha " + robada.aTextoVisible() + ".");
        opciones = calcularOpciones(mano);
    }

    string descripcion = jugador->getNombre();
    if (robadas > 0) {
        descripcion += " roba " + to_string(robadas) + (robadas == 1 ? " ficha" : " fichas") +
                       " de la reserva";
    }

    if (opciones.empty()) {
        // Regla 8: solo pasa sin ficha jugable y con la reserva vacia.
        setPasesConsecutivos(getPasesConsecutivos() + 1);
        descripcion += (robadas > 0) ? " y pasa (sin jugada y la reserva esta vacia)."
                                     : " pasa (sin jugada y la reserva esta vacia).";
    } else {
        ContextoDomino contexto;
        contexto.mano = &mano;
        contexto.cadena = &cadena_;
        contexto.fichasEnReserva = reserva_.getTamano();
        contexto.opciones = &opciones;

        OpcionDomino elegida = jugador->elegirJugadaDomino(contexto, consola);
        if (consola.isEntradaCerrada()) {
            // Sin jugadas automaticas: la cadena y los pases quedan intactos.
            resultadoTurno.estado = ResultadoTurno::Estado::INTERRUMPIDA;
            resultadoTurno.mensaje = "Entrada cerrada: turno cancelado.";
            return resultadoTurno;
        }

        bool valida = false;
        for (size_t i = 0; i < opciones.size(); ++i) {
            if (opciones[i].indiceFicha == elegida.indiceFicha &&
                opciones[i].extremo == elegida.extremo) {
                valida = true;
                break;
            }
        }
        if (!valida) {
            elegida = opciones[0];   // defensa: el Jugador rompio el contrato
        }

        FichaDomino ficha;
        mano.quitar(elegida.indiceFicha, ficha);
        cadena_.colocar(ficha, elegida.extremo);
        setPasesConsecutivos(0);
        descripcion += string(robadas > 0 ? " y coloca " : " coloca ") + ficha.aTextoVisible() +
                       " en el extremo " + nombreExtremo(elegida.extremo) + ".";
    }

    consola.escribirLinea(descripcion);
    registrarJugadaReciente(descripcion);

    if (evaluarFin(asiento)) {
        setTerminada(true);
        resultadoTurno.estado = ResultadoTurno::Estado::TERMINADA;
        return resultadoTurno;
    }

    jugador->finalizarTurno(consola);
    avanzarTurno();
    resultadoTurno.estado = ResultadoTurno::Estado::CONTINUA;
    return resultadoTurno;
}

bool Domino::evaluarFin(size_t asientoQueJugo) {
    const bool sinFichas = manos_[asientoQueJugo].isVacia();
    const bool bloqueo = !sinFichas &&
                         getPasesConsecutivos() >= static_cast<int>(getCantidadJugadores());
    if (!sinFichas && !bloqueo) {
        return false;
    }
    calcularResultado(sinFichas, asientoQueJugo);
    return true;
}

void Domino::calcularResultado(bool sinFichas, size_t asientoGanador) {
    resultado_ = ResultadoPartida();
    resultado_.jugadores.resize(manos_.size());
    for (size_t i = 0; i < manos_.size(); ++i) {
        resultado_.jugadores[i].asiento = i;
        resultado_.jugadores[i].puntaje = 0;
        resultado_.jugadores[i].sumaRestante = manos_[i].getSumaPuntos();
        resultado_.jugadores[i].veredicto = Veredicto::DERROTA;
    }
    if (sinFichas) {
        resultado_.motivo = "un jugador se quedo sin fichas";
        resultado_.jugadores[asientoGanador].veredicto = Veredicto::VICTORIA;
        return;
    }
    resultado_.motivo = "partida bloqueada (todos pasaron consecutivamente)";
    int menorSuma = resultado_.jugadores[0].sumaRestante;
    for (size_t i = 1; i < resultado_.jugadores.size(); ++i) {
        if (resultado_.jugadores[i].sumaRestante < menorSuma) {
            menorSuma = resultado_.jugadores[i].sumaRestante;
        }
    }
    int empatados = 0;
    for (size_t i = 0; i < resultado_.jugadores.size(); ++i) {
        if (resultado_.jugadores[i].sumaRestante == menorSuma) {
            ++empatados;
        }
    }
    for (size_t i = 0; i < resultado_.jugadores.size(); ++i) {
        if (resultado_.jugadores[i].sumaRestante == menorSuma) {
            resultado_.jugadores[i].veredicto =
                (empatados == 1) ? Veredicto::VICTORIA : Veredicto::EMPATE;
        }
    }
}

ResultadoPartida Domino::getResultado() const {
    return resultado_;
}

// ----------------------------------------------------------------------- pantalla

string Domino::describirManoActual() const {
    const size_t asiento = getTurno();
    if (asiento >= manos_.size()) {
        return "(sin mano)";
    }
    return manos_[asiento].aTextoNumerado();
}

void Domino::mostrarEstadoPublico(Consola& consola) const {
    consola.escribirLinea("=== " + getNombre() + " ===");
    consola.escribirLinea("Cadena:");
    const vector<string> lineas = formatearCadena(cadena_);
    for (size_t i = 0; i < lineas.size(); ++i) {
        consola.escribirLinea("  " + lineas[i]);
    }
    if (!cadena_.isVacia()) {
        consola.escribirLinea("Extremos libres: izquierdo = " +
                              to_string(cadena_.getExtremoIzquierdo()) +
                              " | derecho = " + to_string(cadena_.getExtremoDerecho()));
    }
    consola.escribirLinea("Fichas en la reserva: " + to_string(reserva_.getTamano()));
    consola.escribirLinea("Pases consecutivos: " + to_string(getPasesConsecutivos()));

    consola.escribirLinea("Jugadores:");
    const vector<Jugador*>& jugadores = getJugadores();
    for (size_t i = 0; i < jugadores.size(); ++i) {
        const bool esElTurno = (i == getTurno()) && !isTerminada();
        consola.escribirLinea(string(esElTurno ? "  > " : "    ") + jugadores[i]->getNombre() +
                              ": " +
                              (i < manos_.size() ? to_string(manos_[i].getTamano()) : "?") +
                              " fichas");
    }
    if (!jugadasRecientes_.empty()) {
        consola.escribirLinea("Jugadas recientes:");
        for (size_t i = 0; i < jugadasRecientes_.size(); ++i) {
            consola.escribirLinea("  - " + jugadasRecientes_[i]);
        }
    }
    Jugador* actual = getJugadorActual();
    if (actual != nullptr && !isTerminada()) {
        consola.escribirLinea("Turno actual: " + actual->getNombre());
    }
}

void Domino::mostrarResultadoFinal(Consola& consola) const {
    consola.escribirLinea("=== FIN DE LA PARTIDA: " + getNombre() + " ===");
    if (!isTerminada()) {
        consola.escribirLinea("La partida no ha terminado.");
        return;
    }
    consola.escribirLinea("Motivo del cierre: " + resultado_.motivo + ".");
    if (!jugadasRecientes_.empty()) {
        consola.escribirLinea("Ultima jugada: " + jugadasRecientes_.back());
    }
    consola.escribirLinea("Cadena final:");
    const vector<string> lineas = formatearCadena(cadena_);
    for (size_t i = 0; i < lineas.size(); ++i) {
        consola.escribirLinea("  " + lineas[i]);
    }
    consola.escribirLinea("Fichas restantes:");
    const vector<Jugador*>& jugadores = getJugadores();
    string ganadores;
    string empatados;
    for (size_t i = 0; i < resultado_.jugadores.size() && i < jugadores.size(); ++i) {
        const ResultadoJugador& datos = resultado_.jugadores[i];
        consola.escribirLinea("  " + jugadores[i]->getNombre() + ": " +
                              manos_[i].aTextoSimple() + "  -> suma " +
                              to_string(datos.sumaRestante));
        if (datos.veredicto == Veredicto::VICTORIA) {
            ganadores += (ganadores.empty() ? "" : ", ") + jugadores[i]->getNombre();
        } else if (datos.veredicto == Veredicto::EMPATE) {
            empatados += (empatados.empty() ? "" : ", ") + jugadores[i]->getNombre();
        }
    }
    if (!ganadores.empty()) {
        consola.escribirLinea("GANADOR: " + ganadores);
    }
    if (!empatados.empty()) {
        consola.escribirLinea("EMPATE entre: " + empatados);
    }
}

// ------------------------------------------------------------------ persistencia

void Domino::serializar(vector<string>& lineas) const {
    lineas.clear();
    lineas.push_back("TURNO|" + to_string(getTurno()));
    lineas.push_back("PASES|" + to_string(getPasesConsecutivos()));
    lineas.push_back("CADENA|" + unirFichas(cadena_.getFichas()));
    for (size_t i = 0; i < manos_.size(); ++i) {
        lineas.push_back("MANO|" + to_string(i) + "|" + unirFichas(manos_[i].getFichas()));
    }
    lineas.push_back("RESERVA|" + unirFichas(reserva_.getFichas()));
}

bool Domino::deserializar(const vector<string>& lineas, string& error) {
    const size_t cantidad = getCantidadJugadores();
    if (cantidad < MIN_JUGADORES || cantidad > MAX_JUGADORES) {
        error = "Antes de recuperar la partida deben agregarse de " + to_string(MIN_JUGADORES) +
                " a " + to_string(MAX_JUGADORES) + " jugadores.";
        return false;
    }

    bool tieneTurno = false;
    bool tienePases = false;
    bool tieneCadena = false;
    bool tieneReserva = false;
    int turno = 0;
    int pases = 0;
    vector<FichaDomino> fichasCadena;
    vector<FichaDomino> fichasReserva;
    vector<vector<FichaDomino> > fichasManos(cantidad);
    vector<bool> tieneMano(cantidad, false);

    for (size_t i = 0; i < lineas.size(); ++i) {
        const string prefijo = "linea " + to_string(i + 1) + ": ";
        const vector<string> campos = GestorArchivos::dividir(lineas[i], '|');
        const string& clave = campos[0];

        if (clave == "TURNO") {
            if (campos.size() != 2 || tieneTurno || !GestorArchivos::aEntero(campos[1], turno)) {
                error = prefijo + "TURNO invalido o repetido.";
                return false;
            }
            tieneTurno = true;
        } else if (clave == "PASES") {
            if (campos.size() != 2 || tienePases || !GestorArchivos::aEntero(campos[1], pases)) {
                error = prefijo + "PASES invalido o repetido.";
                return false;
            }
            tienePases = true;
        } else if (clave == "CADENA") {
            if (campos.size() != 2 || tieneCadena || !parsearFichas(campos[1], fichasCadena)) {
                error = prefijo + "CADENA invalida o repetida.";
                return false;
            }
            tieneCadena = true;
        } else if (clave == "RESERVA") {
            if (campos.size() != 2 || tieneReserva || !parsearFichas(campos[1], fichasReserva)) {
                error = prefijo + "RESERVA invalida o repetida.";
                return false;
            }
            tieneReserva = true;
        } else if (clave == "MANO") {
            int asiento = 0;
            if (campos.size() != 3 || !GestorArchivos::aEntero(campos[1], asiento) || asiento < 0 ||
                static_cast<size_t>(asiento) >= cantidad ||
                tieneMano[static_cast<size_t>(asiento)] ||
                !parsearFichas(campos[2], fichasManos[static_cast<size_t>(asiento)])) {
                error = prefijo + "MANO invalida, repetida o de un asiento inexistente.";
                return false;
            }
            tieneMano[static_cast<size_t>(asiento)] = true;
        } else {
            error = prefijo + "clave desconocida '" + clave + "'.";
            return false;
        }
    }

    if (!tieneTurno || !tienePases || !tieneCadena || !tieneReserva) {
        error = "Faltan datos: se requieren TURNO, PASES, CADENA y RESERVA.";
        return false;
    }
    for (size_t asiento = 0; asiento < cantidad; ++asiento) {
        if (!tieneMano[asiento]) {
            error = "Falta la MANO del asiento " + to_string(asiento) + ".";
            return false;
        }
        if (fichasManos[asiento].empty()) {
            error = "La mano del asiento " + to_string(asiento) +
                    " esta vacia: una partida terminada no puede recuperarse.";
            return false;
        }
    }
    if (turno < 0 || static_cast<size_t>(turno) >= cantidad) {
        error = "TURNO fuera de rango.";
        return false;
    }
    if (pases < 0 || static_cast<size_t>(pases) >= cantidad) {
        error = "PASES fuera de rango (debe ser menor que la cantidad de jugadores).";
        return false;
    }
    if (pases > 0 && !fichasReserva.empty()) {
        // Un pase solo ocurre con la reserva vacia, y la reserva nunca se vuelve a llenar.
        error = "Estado inconsistente: no puede haber pases consecutivos con fichas en la reserva.";
        return false;
    }
    if (fichasCadena.empty()) {
        error = "La cadena no puede estar vacia en una partida en curso.";
        return false;
    }
    CadenaDomino cadenaNueva;
    if (!cadenaNueva.restaurar(fichasCadena)) {
        error = "La cadena es inconsistente: dos fichas contiguas no empalman.";
        return false;
    }

    // Las 28 fichas deben aparecer exactamente una vez entre cadena, manos y reserva.
    bool vistas[FichaDomino::VALOR_MAXIMO + 1][FichaDomino::VALOR_MAXIMO + 1];
    for (int a = 0; a <= FichaDomino::VALOR_MAXIMO; ++a) {
        for (int b = 0; b <= FichaDomino::VALOR_MAXIMO; ++b) {
            vistas[a][b] = false;
        }
    }
    size_t total = 0;
    vector<const vector<FichaDomino>*> grupos;
    grupos.push_back(&fichasCadena);
    grupos.push_back(&fichasReserva);
    for (size_t asiento = 0; asiento < cantidad; ++asiento) {
        grupos.push_back(&fichasManos[asiento]);
    }
    for (size_t g = 0; g < grupos.size(); ++g) {
        for (size_t i = 0; i < grupos[g]->size(); ++i) {
            const FichaDomino& ficha = (*grupos[g])[i];
            const int menor = ficha.getIzquierda() < ficha.getDerecha() ? ficha.getIzquierda()
                                                                        : ficha.getDerecha();
            const int mayor = ficha.getMayorValor();
            if (vistas[menor][mayor]) {
                error = "La ficha " + ficha.aTextoVisible() + " aparece repetida.";
                return false;
            }
            vistas[menor][mayor] = true;
            ++total;
        }
    }
    if (total != 28) {
        error = "Se esperaban 28 fichas en total y hay " + to_string(total) + ".";
        return false;
    }

    // Todo valido: se reemplaza el estado.
    deque<FichaDomino> ordenReserva(fichasReserva.begin(), fichasReserva.end());
    cadena_ = cadenaNueva;
    reserva_.restaurar(ordenReserva);
    manos_.assign(cantidad, ManoDomino());
    for (size_t asiento = 0; asiento < cantidad; ++asiento) {
        manos_[asiento].restaurar(fichasManos[asiento]);
    }
    jugadasRecientes_.clear();
    resultado_ = ResultadoPartida();
    restaurarEstadoComun(static_cast<size_t>(turno), pases);
    return true;
}

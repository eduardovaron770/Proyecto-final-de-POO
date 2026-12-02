#include "SistemaConsola.h"

#include <exception>
#include <iostream>
#include <vector>

#include "../juegos/Juego.h"
#include "../juegos/Jugador.h"
#include "../juegos/JugadorBot.h"
#include "../juegos/JugadorHumano.h"
#include "Perfil.h"

using namespace std;

namespace {

// Trunca a lo sumo "maximoBytes" sin partir una secuencia UTF-8 por la mitad.
string truncarUtf8(const string& texto, size_t maximoBytes) {
    if (texto.size() <= maximoBytes) {
        return texto;
    }
    size_t corte = maximoBytes;
    // Los bytes de continuacion UTF-8 tienen la forma 10xxxxxx: retroceder hasta el inicio.
    while (corte > 0 && (static_cast<unsigned char>(texto[corte]) & 0xC0) == 0x80) {
        --corte;
    }
    return texto.substr(0, corte);
}

}  // namespace

SistemaConsola::SistemaConsola()
    : consola_(cin, cout),
      archivos_("datos"),
      registro_(),
      estadisticas_(),
      diccionario_(),
      repoJugadores_(archivos_),
      repoEstadisticas_(archivos_),
      fabrica_(&diccionario_),
      juegoActivo_(nullptr),
      idRanuraActual_(0),
      nombrePartidaActual_(),
      resultadoRegistrado_(false) {}

SistemaConsola::~SistemaConsola() {
    liberarJuegoActivo();   // primero la partida; luego C++ destruye los miembros en orden inverso
}

int SistemaConsola::getIdRanuraActual() const {
    return idRanuraActual_;
}

bool SistemaConsola::setIdRanuraActual(int idRanura) {
    if (idRanura < 0) {
        return false;
    }
    idRanuraActual_ = idRanura;
    return true;
}

const string& SistemaConsola::getNombrePartidaActual() const {
    return nombrePartidaActual_;
}

bool SistemaConsola::setNombrePartidaActual(const string& nombre) {
    if (nombre.size() > 40) {
        return false;
    }
    for (size_t i = 0; i < nombre.size(); ++i) {
        unsigned char caracter = static_cast<unsigned char>(nombre[i]);
        if (caracter < 32 || caracter == 127 || caracter == '|' || caracter == ',' ||
            caracter == ';') {
            return false;
        }
    }
    nombrePartidaActual_ = nombre;
    return true;
}

bool SistemaConsola::isPartidaActiva() const {
    return juegoActivo_ != nullptr;
}

int SistemaConsola::ejecutar() {
    try {
        cargarDatosGuardados();
        cargarDiccionario();
        menuPrincipal();
    } catch (const exception& excepcion) {
        liberarJuegoActivo();
        consola_.escribirLinea(string("Error inesperado: ") + excepcion.what());
        return 1;
    }
    liberarJuegoActivo();
    return 0;
}

void SistemaConsola::cargarDatosGuardados() {
    string mensaje;
    // Primero los jugadores: las estadisticas se validan contra ellos.
    repoJugadores_.cargar(registro_, mensaje);
    if (!mensaje.empty()) {
        consola_.escribirLinea(mensaje);
    }
    repoEstadisticas_.cargar(registro_, estadisticas_, mensaje);
    if (!mensaje.empty()) {
        consola_.escribirLinea(mensaje);
    }
}

void SistemaConsola::guardarJugadores() {
    string mensaje;
    if (!repoJugadores_.guardar(registro_, mensaje)) {
        consola_.escribirLinea("Aviso: no se pudieron guardar los jugadores en disco: " + mensaje);
        consola_.escribirLinea("Los datos siguen en memoria durante esta sesion.");
    } else if (!mensaje.empty()) {
        consola_.escribirLinea(mensaje);
    }
}

void SistemaConsola::guardarEstadisticas() {
    string mensaje;
    if (!repoEstadisticas_.guardar(registro_, estadisticas_, mensaje)) {
        consola_.escribirLinea("Aviso: no se pudieron guardar las estadisticas en disco: " +
                               mensaje);
        consola_.escribirLinea("Los datos siguen en memoria durante esta sesion.");
    } else if (!mensaje.empty()) {
        consola_.escribirLinea(mensaje);
    }
}

void SistemaConsola::cargarDiccionario() {
    string error;
    if (diccionario_.cargar(archivos_.getRuta("diccionario.txt"), error)) {
        string aviso = "Diccionario cargado: " + to_string(diccionario_.getTamano()) + " palabras.";
        if (diccionario_.getLineasIgnoradas() > 0) {
            aviso += " Se ignoraron " + to_string(diccionario_.getLineasIgnoradas()) +
                     " lineas con caracteres fuera de A-Z.";
        }
        consola_.escribirLinea(aviso);
    } else {
        consola_.escribirLinea("Aviso: " + error + " Scrabble no estara disponible.");
    }
}

void SistemaConsola::menuPrincipal() {
    bool salir = false;
    while (!salir) {
        consola_.escribirLinea();
        consola_.escribirLinea("=== CONSOLA DE JUEGOS DE MESA ===");
        consola_.escribirLinea("1. Registrar jugador");
        consola_.escribirLinea("2. Listar jugadores");
        consola_.escribirLinea("3. Nueva partida");
        consola_.escribirLinea("4. Estadisticas");
        consola_.escribirLinea("0. Salir");
        bool ok = false;
        int opcion = consola_.leerEntero("Opcion", 0, 4, ok);
        if (!ok) {
            break;   // entrada cerrada
        }
        switch (opcion) {
            case 1: registrarJugador();  break;
            case 2: listarJugadores();   break;
            case 3: menuNuevaPartida();  break;
            case 4: mostrarEstadisticas(); break;
            case 0: salir = true;        break;
            default: break;
        }
    }
}

void SistemaConsola::registrarJugador() {
    string id;
    string nombre;
    consola_.escribir("ID unico (letras/numeros, max 15): ");
    if (!consola_.leerLinea(id)) {
        return;
    }
    consola_.escribir("Nombre (max 30 caracteres): ");
    if (!consola_.leerLinea(nombre)) {
        return;
    }
    string error;
    Perfil* perfil = registro_.registrar(id, nombre, error);
    if (perfil == nullptr) {
        consola_.escribirLinea("No se registro: " + error);
        return;
    }
    consola_.escribirLinea("Jugador registrado: " + perfil->getNombre() + " (" + perfil->getId() +
                           ")");
    guardarJugadores();   // escritura atomica en datos/jugadores.txt
}

void SistemaConsola::listarJugadores() {
    const vector<Perfil*>& perfiles = registro_.getPerfiles();
    consola_.escribirLinea();
    if (perfiles.empty()) {
        consola_.escribirLinea("No hay jugadores registrados.");
        return;
    }
    consola_.escribirLinea("Jugadores registrados (" + to_string(perfiles.size()) + "):");
    for (size_t i = 0; i < perfiles.size(); ++i) {
        consola_.escribirLinea(to_string(i + 1) + ". " + perfiles[i]->getNombre() + "  [ID: " +
                               perfiles[i]->getId() + "]");
    }
}

void SistemaConsola::mostrarEstadisticas() {
    const TipoJuego juegos[] = {TipoJuego::DOMINO, TipoJuego::SCRABBLE};
    const size_t cantidadJuegos = sizeof(juegos) / sizeof(juegos[0]);
    const vector<Perfil*>& perfiles = registro_.getPerfiles();

    consola_.escribirLinea();
    consola_.escribirLinea("=== ESTADISTICAS ===");
    if (perfiles.empty()) {
        consola_.escribirLinea("No hay jugadores registrados.");
    }
    for (size_t i = 0; i < perfiles.size(); ++i) {
        consola_.escribirLinea(perfiles[i]->getNombre() + " (" + perfiles[i]->getId() + ")");
        for (size_t j = 0; j < cantidadJuegos; ++j) {
            const ResumenJuego& resumen = perfiles[i]->getResumen(juegos[j]);
            consola_.escribirLinea("  " + FabricaJuegos::nombreJuego(juegos[j]) +
                                   ": terminadas=" + to_string(resumen.terminadas) +
                                   " victorias=" + to_string(resumen.victorias) +
                                   " empates=" + to_string(resumen.empates) +
                                   " derrotas=" + to_string(resumen.derrotas));
        }
    }
    consola_.escribirLinea("Partidas terminadas por juego (cada partida cuenta una vez):");
    for (size_t j = 0; j < cantidadJuegos; ++j) {
        consola_.escribirLinea("  " + FabricaJuegos::nombreJuego(juegos[j]) + ": " +
                               to_string(estadisticas_.getTotalTerminadas(juegos[j])));
    }
}

void SistemaConsola::menuNuevaPartida() {
    liberarJuegoActivo();
    if (registro_.getCantidad() == 0) {
        consola_.escribirLinea("Primero registre jugadores (opcion 1 del menu principal).");
        return;
    }
    consola_.escribirLinea();
    consola_.escribirLinea("--- NUEVA PARTIDA ---");
    consola_.escribirLinea("1. Domino con robo de fichas");
    consola_.escribirLinea("2. Scrabble adaptado");
    consola_.escribirLinea("0. Volver");
    bool ok = false;
    int opcion = consola_.leerEntero("Juego", 0, 2, ok);
    if (!ok || opcion == 0) {
        return;
    }
    TipoJuego tipo = (opcion == 1) ? TipoJuego::DOMINO : TipoJuego::SCRABBLE;

    juegoActivo_ = fabrica_.crear(tipo);   // desde aqui SistemaConsola es el propietario
    if (juegoActivo_ == nullptr) {
        consola_.escribirLinea("No se pudo crear el juego.");
        return;
    }
    resultadoRegistrado_ = false;

    // Disponibilidad previa: evita pedir participantes para una partida que no podra iniciar.
    string motivoNoDisponible;
    if (!juegoActivo_->isDisponible(motivoNoDisponible)) {
        consola_.escribirLinea(motivoNoDisponible);
        liberarJuegoActivo();
        return;
    }

    consola_.escribirLinea();
    consola_.escribirLinea(juegoActivo_->getInstrucciones());

    if (!seleccionarParticipantes(tipo)) {
        liberarJuegoActivo();
        return;
    }
    string motivo;
    if (!juegoActivo_->puedeIniciar(motivo)) {
        consola_.escribirLinea("No se puede iniciar: " + motivo);
        liberarJuegoActivo();
        return;
    }

    juegoActivo_->iniciarPartida(consola_);
    idRanuraActual_ = 0;

    string nombrePartida = FabricaJuegos::nombreJuego(tipo) + " - ";
    const vector<Jugador*>& jugadores = juegoActivo_->getJugadores();
    for (size_t i = 0; i < jugadores.size(); ++i) {
        if (i > 0) {
            nombrePartida += " vs ";
        }
        nombrePartida += jugadores[i]->getNombre();
    }
    nombrePartida = truncarUtf8(nombrePartida, 40);
    setNombrePartidaActual(nombrePartida);

    jugarPartidaActiva();
}

bool SistemaConsola::seleccionarParticipantes(TipoJuego tipo) {
    // La capacidad de admitir Bots la decide el propio Jugador (polimorfismo), no el tipo de juego.
    JugadorBot sonda(1);
    const bool permiteBots = sonda.admiteJuego(tipo);

    const int minimoJugadores = static_cast<int>(Juego::MIN_JUGADORES);
    const int maximoJugadores = static_cast<int>(Juego::MAX_JUGADORES);
    const int disponibles = static_cast<int>(registro_.getCantidad());
    const int minHumanos = permiteBots ? 1 : minimoJugadores;
    const int maxHumanos = disponibles < maximoJugadores ? disponibles : maximoJugadores;

    if (maxHumanos < minHumanos) {
        consola_.escribirLinea("Se necesitan al menos " + to_string(minHumanos) +
                               " jugadores registrados para este juego.");
        return false;
    }

    bool ok = false;
    int humanos = minHumanos;
    if (minHumanos < maxHumanos) {
        humanos = consola_.leerEntero("Cantidad de jugadores humanos", minHumanos, maxHumanos, ok);
        if (!ok) {
            return false;
        }
    }

    int bots = 0;
    if (permiteBots) {
        const int maxBots = maximoJugadores - humanos;
        const int minBots = humanos < minimoJugadores ? minimoJugadores - humanos : 0;
        bots = minBots;
        if (minBots < maxBots) {
            bots = consola_.leerEntero("Cantidad de Bots", minBots, maxBots, ok);
            if (!ok) {
                return false;
            }
        }
    }

    const vector<Perfil*>& perfiles = registro_.getPerfiles();
    vector<const Perfil*> elegidos;
    for (int i = 0; i < humanos; ++i) {
        bool agregado = false;
        while (!agregado) {
            consola_.escribirLinea();
            for (size_t k = 0; k < perfiles.size(); ++k) {
                bool yaElegido = false;
                for (size_t m = 0; m < elegidos.size(); ++m) {
                    if (elegidos[m] == perfiles[k]) {
                        yaElegido = true;
                    }
                }
                consola_.escribirLinea(to_string(k + 1) + ". " + perfiles[k]->getNombre() +
                                       (yaElegido ? "  (ya elegido)" : ""));
            }
            int seleccion = consola_.leerEntero("Jugador " + to_string(i + 1), 1,
                                                static_cast<int>(perfiles.size()), ok);
            if (!ok) {
                return false;
            }
            Perfil* perfil = perfiles[static_cast<size_t>(seleccion - 1)];
            bool repetido = false;
            for (size_t m = 0; m < elegidos.size(); ++m) {
                if (elegidos[m] == perfil) {
                    repetido = true;
                }
            }
            if (repetido) {
                consola_.escribirLinea("Ese jugador ya esta en la partida. Elija otro.");
                continue;
            }
            Jugador* nuevo = new JugadorHumano(perfil);
            string error;
            if (juegoActivo_->agregarJugador(nuevo, error)) {
                elegidos.push_back(perfil);
                agregado = true;
            } else {
                delete nuevo;   // la propiedad no se transfirio
                consola_.escribirLinea(error);
            }
        }
    }

    for (int numero = 1; numero <= bots; ++numero) {
        Jugador* bot = new JugadorBot(numero);
        string error;
        if (!juegoActivo_->agregarJugador(bot, error)) {
            delete bot;
            consola_.escribirLinea(error);
            return false;
        }
    }
    return true;
}

void SistemaConsola::jugarPartidaActiva() {
    while (juegoActivo_ != nullptr && !juegoActivo_->isTerminada()) {
        juegoActivo_->presentarTurno(consola_);

        bool actuar = false;
        while (!actuar) {
            ComandoTurno comando = juegoActivo_->solicitarComando(consola_);
            if (consola_.isEntradaCerrada()) {
                liberarJuegoActivo();
                return;
            }
            if (comando == ComandoTurno::GUARDAR) {
                guardarPartidaActual();
            } else if (comando == ComandoTurno::ABANDONAR) {
                bool ok = false;
                int respuesta = consola_.leerEntero(
                    "Abandonar sin contar la partida? (1 = si, 2 = no)", 1, 2, ok);
                if (!ok || respuesta == 1) {
                    consola_.limpiarPantalla();
                    consola_.escribirLinea("Partida abandonada (no se registran estadisticas).");
                    liberarJuegoActivo();
                    return;
                }
            } else {
                actuar = true;
            }
        }

        ResultadoTurno resultado = juegoActivo_->ejecutarAccion(consola_);
        if (resultado.estado == ResultadoTurno::Estado::INTERRUMPIDA ||
            consola_.isEntradaCerrada()) {
            liberarJuegoActivo();
            return;
        }
        if (!resultado.mensaje.empty()) {
            consola_.escribirLinea(resultado.mensaje);
        }
        if (resultado.estado == ResultadoTurno::Estado::TERMINADA) {
            break;
        }
    }
    if (juegoActivo_ != nullptr) {
        finalizarPartida();
    }
}

bool SistemaConsola::guardarPartidaActual() {
    consola_.escribirLinea("El guardado de partidas se implementa en la siguiente entrega.");
    return false;
}

void SistemaConsola::finalizarPartida() {
    if (juegoActivo_ == nullptr) {
        return;
    }
    consola_.limpiarPantalla();
    ResultadoPartida resultado = juegoActivo_->getResultado();
    juegoActivo_->mostrarResultadoFinal(consola_);
    if (!resultadoRegistrado_) {
        // Estadisticas UNA sola vez y ANTES de liberar la partida (se leen sus jugadores).
        estadisticas_.registrarPartida(juegoActivo_->getTipo(), resultado,
                                       juegoActivo_->getJugadores());
        resultadoRegistrado_ = true;
        guardarEstadisticas();   // escritura atomica en datos/estadisticas.txt
    }
    consola_.confirmar("Presione ENTER para volver al menu...");
    liberarJuegoActivo();
}

void SistemaConsola::liberarJuegoActivo() {
    delete juegoActivo_;   // destructor virtual: libera tambien a los Jugador
    juegoActivo_ = nullptr;
    idRanuraActual_ = 0;
    nombrePartidaActual_.clear();
    resultadoRegistrado_ = false;
}

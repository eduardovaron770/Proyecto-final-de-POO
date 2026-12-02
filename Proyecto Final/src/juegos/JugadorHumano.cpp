#include "JugadorHumano.h"

#include <sstream>

#include "../domino/FichaDomino.h"
#include "../domino/ManoDomino.h"
#include "../nucleo/Consola.h"
#include "../nucleo/Perfil.h"

using namespace std;

namespace {

string identificadorDe(const Perfil* perfil) {
    return perfil != nullptr ? perfil->getId() : string();
}

string nombreDe(const Perfil* perfil) {
    return perfil != nullptr ? perfil->getNombre() : string();
}

string aMayusculas(const string& texto) {
    string resultado = texto;
    for (size_t i = 0; i < resultado.size(); ++i) {
        if (resultado[i] >= 'a' && resultado[i] <= 'z') {
            resultado[i] = static_cast<char>(resultado[i] - 'a' + 'A');
        }
    }
    return resultado;
}

// Valida solo la SINTAXIS de la entrada ("H 5 3 CASA", "V 2 4 SOL" o "PASAR").
// Las reglas del juego las valida Scrabble.
bool analizarJugada(const string& linea, JugadaScrabble& jugada, string& error) {
    istringstream flujo(linea);
    string primero;
    if (!(flujo >> primero)) {
        error = "Entrada vacia.";
        return false;
    }
    const string mayusculas = aMayusculas(primero);
    if (mayusculas == "PASAR") {
        jugada = JugadaScrabble();
        jugada.pasar = true;
        return true;
    }
    if (mayusculas != "H" && mayusculas != "V") {
        error = "Escriba H o V seguido de fila, columna y palabra (o PASAR).";
        return false;
    }
    int fila = 0;
    int columna = 0;
    string palabra;
    if (!(flujo >> fila >> columna >> palabra)) {
        error = "Formato incorrecto. Ejemplo: H 5 3 CASA";
        return false;
    }
    string sobrante;
    if (flujo >> sobrante) {
        error = "Hay datos de mas al final de la jugada.";
        return false;
    }
    if (fila < 1 || fila > 10 || columna < 1 || columna > 10) {
        error = "Fila y columna deben estar entre 1 y 10.";
        return false;
    }
    palabra = aMayusculas(palabra);
    for (size_t i = 0; i < palabra.size(); ++i) {
        if (palabra[i] < 'A' || palabra[i] > 'Z') {
            error = "La palabra solo puede tener letras de la A a la Z (sin tildes ni N con tilde).";
            return false;
        }
    }
    jugada = JugadaScrabble();
    jugada.pasar = false;
    jugada.sentido = mayusculas[0];
    jugada.fila = fila;
    jugada.columna = columna;
    jugada.palabra = palabra;
    return true;
}

}  // namespace

JugadorHumano::JugadorHumano(Perfil* perfil)
    : Jugador(identificadorDe(perfil), nombreDe(perfil)), perfil_(perfil) {}

JugadorHumano::~JugadorHumano() {
    // perfil_ NO se libera: pertenece a RegistroJugadores.
}

char JugadorHumano::getTipoSerializado() const {
    return 'H';
}

Perfil* JugadorHumano::getPerfil() const {
    return perfil_;
}

bool JugadorHumano::admiteJuego(TipoJuego /*juego*/) const {
    return true;
}

void JugadorHumano::confirmarInicioTurno(Consola& consola) {
    consola.confirmar("Turno de " + getNombre() +
                      ". Pase el equipo a esa persona y presione ENTER para continuar...");
    consola.limpiarPantalla();
}

void JugadorHumano::mostrarManoPrivada(Consola& consola, const string& texto) {
    consola.escribirLinea();
    consola.escribirLinea("--- Mano de " + getNombre() + " (privada) ---");
    consola.escribirLinea(texto);
}

void JugadorHumano::mostrarMensajePrivado(Consola& consola, const string& texto) {
    consola.escribirLinea(texto);
}

ComandoTurno JugadorHumano::elegirComandoPrevio(Consola& consola) {
    consola.escribirLinea();
    consola.escribirLinea("1. Jugar el turno");
    consola.escribirLinea("2. Guardar partida (antes de actuar)");
    consola.escribirLinea("3. Abandonar partida");
    bool ok = false;
    int opcion = consola.leerEntero("Opcion", 1, 3, ok);
    if (!ok) {
        return ComandoTurno::ABANDONAR;   // entrada cerrada: el controlador cierra limpiamente
    }
    if (opcion == 2) {
        return ComandoTurno::GUARDAR;
    }
    if (opcion == 3) {
        return ComandoTurno::ABANDONAR;
    }
    return ComandoTurno::ACTUAR;
}

OpcionDomino JugadorHumano::elegirJugadaDomino(const ContextoDomino& contexto, Consola& consola) {
    OpcionDomino predeterminada;
    if (contexto.opciones == nullptr || contexto.opciones->empty()) {
        return predeterminada;
    }
    const vector<OpcionDomino>& opciones = *contexto.opciones;

    if (contexto.mano != nullptr) {
        consola.escribirLinea("Su mano: " + contexto.mano->aTextoNumerado());
    }
    consola.escribirLinea("Jugadas validas:");
    for (size_t i = 0; i < opciones.size(); ++i) {
        string ficha = "ficha #" + to_string(opciones[i].indiceFicha + 1);
        if (contexto.mano != nullptr && opciones[i].indiceFicha < contexto.mano->getTamano()) {
            ficha += " " + contexto.mano->getFicha(opciones[i].indiceFicha).aTextoVisible();
        }
        consola.escribirLinea(to_string(i + 1) + ") " + ficha + " en el extremo " +
                              (opciones[i].extremo == Extremo::IZQUIERDO ? "izquierdo" : "derecho"));
    }
    bool ok = false;
    int seleccion = consola.leerEntero("Elija una jugada", 1, static_cast<int>(opciones.size()), ok);
    if (!ok) {
        return opciones[0];   // entrada cerrada: Domino detecta el cierre y cancela el turno
    }
    return opciones[static_cast<size_t>(seleccion - 1)];
}

JugadaScrabble JugadorHumano::elegirJugadaScrabble(const ContextoScrabble& /*contexto*/,
                                                   Consola& consola) {
    consola.escribirLinea("Escriba su jugada: H|V fila columna PALABRA (ej: H 5 3 CASA) o PASAR.");
    string linea;
    while (true) {
        consola.escribir("Jugada> ");
        if (!consola.leerLinea(linea)) {
            JugadaScrabble cierre;
            cierre.pasar = true;   // entrada cerrada: el controlador la detecta y sale
            return cierre;
        }
        JugadaScrabble jugada;
        string error;
        if (analizarJugada(linea, jugada, error)) {
            return jugada;
        }
        consola.escribirLinea(error);
    }
}

void JugadorHumano::finalizarTurno(Consola& consola) {
    consola.limpiarPantalla();   // oculta la mano del jugador que acaba de jugar
}

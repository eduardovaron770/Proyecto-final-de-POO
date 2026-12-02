#include "Scrabble.h"

#include "../juegos/Jugador.h"
#include "../nucleo/Consola.h"
#include "Diccionario.h"

using namespace std;

Scrabble::Scrabble(const Diccionario* diccionario) : Juego(), diccionario_(diccionario) {}

Scrabble::~Scrabble() {
    // diccionario_ NO se libera: pertenece a SistemaConsola.
}

const Diccionario* Scrabble::getDiccionario() const {
    return diccionario_;
}

TipoJuego Scrabble::getTipo() const {
    return TipoJuego::SCRABBLE;
}

string Scrabble::getNombre() const {
    return "Scrabble adaptado";
}

string Scrabble::getInstrucciones() const {
    return "SCRABBLE ADAPTADO (tablero 10x10, 2 a 4 jugadores)\n"
           "[Version base: las reglas completas se implementan en la siguiente entrega.]";
}

bool Scrabble::isDisponible(string& motivo) const {
    if (diccionario_ == nullptr || !diccionario_->isCargado()) {
        motivo = "Scrabble no esta disponible: falta datos/diccionario.txt valido.";
        return false;
    }
    return true;
}

bool Scrabble::puedeIniciar(string& motivo) const {
    if (!Juego::puedeIniciar(motivo)) {
        return false;
    }
    return isDisponible(motivo);
}

void Scrabble::iniciarPartida(Consola& consola) {
    setTerminada(false);
    setTurno(0);
    setPasesConsecutivos(0);
    consola.escribirLinea("[BASE] Scrabble iniciado sin reglas todavia. Use 'Jugar' para avanzar "
                          "turnos o 'Abandonar' para salir.");
}

ResultadoTurno Scrabble::ejecutarAccion(Consola& consola) {
    Jugador* jugador = getJugadorActual();
    if (jugador != nullptr) {
        consola.escribirLinea("[BASE] " + jugador->getNombre() + " juega un turno vacio.");
        jugador->finalizarTurno(consola);
    }
    avanzarTurno();
    ResultadoTurno resultado;
    resultado.estado = ResultadoTurno::Estado::CONTINUA;
    return resultado;
}

ResultadoPartida Scrabble::getResultado() const {
    ResultadoPartida resultado;
    resultado.motivo = "Version base sin reglas";
    return resultado;
}

void Scrabble::mostrarEstadoPublico(Consola& consola) const {
    Jugador* jugador = getJugadorActual();
    consola.escribirLinea("=== " + getNombre() + " ===");
    consola.escribirLinea("Participantes: " + to_string(getCantidadJugadores()));
    if (jugador != nullptr) {
        consola.escribirLinea("Turno actual: " + jugador->getNombre());
    }
}

void Scrabble::mostrarResultadoFinal(Consola& consola) const {
    consola.escribirLinea("[BASE] Sin resultado: el juego aun no implementa sus reglas.");
}

void Scrabble::serializar(vector<string>& lineas) const {
    lineas.clear();
}

bool Scrabble::deserializar(const vector<string>& /*lineas*/, string& error) {
    error = "La recuperacion de Scrabble se implementa en la siguiente entrega.";
    return false;
}

string Scrabble::describirManoActual() const {
    return "(las letras estaran disponibles cuando se implementen las reglas)";
}

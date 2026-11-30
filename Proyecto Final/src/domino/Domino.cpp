#include "Domino.h"

#include "../juegos/Jugador.h"
#include "../nucleo/Consola.h"

using namespace std;

Domino::Domino() : Juego() {}

Domino::~Domino() {}

TipoJuego Domino::getTipo() const {
    return TipoJuego::DOMINO;
}

string Domino::getNombre() const {
    return "Domino con robo de fichas";
}

string Domino::getInstrucciones() const {
    return "DOMINO CON ROBO DE FICHAS (doble seis, 2 a 4 jugadores)\n"
           "[Version base: las reglas completas se implementan en la siguiente entrega.]";
}

void Domino::iniciarPartida(Consola& consola) {
    setTerminada(false);
    setTurno(0);
    setPasesConsecutivos(0);
    consola.escribirLinea("[BASE] Domino iniciado sin reglas todavia. Use 'Jugar' para avanzar "
                          "turnos o 'Abandonar' para salir.");
}

ResultadoTurno Domino::ejecutarAccion(Consola& consola) {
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

ResultadoPartida Domino::getResultado() const {
    ResultadoPartida resultado;
    resultado.motivo = "Version base sin reglas";
    return resultado;
}

void Domino::mostrarEstadoPublico(Consola& consola) const {
    Jugador* jugador = getJugadorActual();
    consola.escribirLinea("=== " + getNombre() + " ===");
    consola.escribirLinea("Participantes: " + to_string(getCantidadJugadores()));
    if (jugador != nullptr) {
        consola.escribirLinea("Turno actual: " + jugador->getNombre());
    }
}

void Domino::mostrarResultadoFinal(Consola& consola) const {
    consola.escribirLinea("[BASE] Sin resultado: el juego aun no implementa sus reglas.");
}

void Domino::serializar(vector<string>& lineas) const {
    lineas.clear();   // sin estado propio todavia
}

bool Domino::deserializar(const vector<string>& /*lineas*/, string& error) {
    error = "La recuperacion de Domino se implementa en la siguiente entrega.";
    return false;
}

string Domino::describirManoActual() const {
    return "(la mano estara disponible cuando se implementen las reglas)";
}

#include "Juego.h"

Juego::Juego(TipoJuego tipo)
    : tipoJuego(tipo),
      estado(EstadoPartida::NO_INICIADA),
      indiceTurnoActual(0),
      numeroTurno(1),
      motivoFinalizacion("") {}

Juego::~Juego() {
    limpiarJugadores();
}

void Juego::limpiarJugadores() {
    for (size_t i = 0; i < jugadores.size(); ++i) {
        delete jugadores[i];
    }
    jugadores.clear();
}

void Juego::avanzarTurno() {
    if (!jugadores.empty()) {
        indiceTurnoActual = (indiceTurnoActual + 1) % static_cast<int>(jugadores.size());
        numeroTurno += 1;
    }
}

TipoJuego Juego::getTipoJuego() const {
    return tipoJuego;
}

EstadoPartida Juego::getEstado() const {
    return estado;
}

int Juego::getIndiceTurnoActual() const {
    return indiceTurnoActual;
}

int Juego::getNumeroTurno() const {
    return numeroTurno;
}

const std::vector<Jugador*>& Juego::getJugadores() const {
    return jugadores;
}

void Juego::pausarPartida() {
    if (estado == EstadoPartida::EN_CURSO) {
        estado = EstadoPartida::PAUSADA;
    }
}

void Juego::reanudarPartida() {
    if (estado == EstadoPartida::PAUSADA) {
        estado = EstadoPartida::EN_CURSO;
    }
}



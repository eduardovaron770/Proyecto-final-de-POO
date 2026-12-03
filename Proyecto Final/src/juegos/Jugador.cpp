#include "Jugador.h"

Jugador::Jugador(const std::string& alias, TipoJugador tipo)
    : alias(alias), nombreVisible(alias), tipo(tipo), puntaje(0) {}

Jugador::~Jugador() {}

const std::string& Jugador::getAlias() const {
    return alias;
}

const std::string& Jugador::getNombreVisible() const {
    return nombreVisible;
}

TipoJugador Jugador::getTipo() const {
    return tipo;
}

int Jugador::getPuntaje() const {
    return puntaje;
}

void Jugador::setPuntaje(int nuevoPuntaje) {
    puntaje = nuevoPuntaje;
}

void Jugador::sumarPuntaje(int delta) {
    puntaje += delta;
}

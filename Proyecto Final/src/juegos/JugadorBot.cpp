#include "JugadorBot.h"
#include "../domino/Domino.h"
#include "../scrabble/Scrabble.h"

JugadorBot::JugadorBot(const std::string& nombreBot)
    : Jugador(nombreBot, TipoJugador::BOT) {}

JugadorBot::~JugadorBot() {}

bool JugadorBot::esBot() const {
    return true;
}

int JugadorBot::decidirTurnoDomino(Domino& juego, int indiceJugador) {
    return juego.procesarTurnoBot(indiceJugador);
}

int JugadorBot::decidirTurnoScrabble(Scrabble& juego, int indiceJugador) {
    return juego.procesarTurnoBot(indiceJugador);
}



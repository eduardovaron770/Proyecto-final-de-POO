#include "JugadorBot.h"
#include "../domino/Domino.h"
#include "../scrabble/Scrabble.h"

JugadorBot::JugadorBot(const std::string& nombreBot)
    : Jugador(nombreBot, TipoJugador::BOT) {
    if (nombreBot.size() > 4 && nombreBot.compare(0, 4, "Bot_") == 0) {
        nombreVisible = "Oponente automatico " + nombreBot.substr(4);
    } else {
        // Mantener el objeto seguro incluso si llega un alias de bot malformado
        // desde un archivo guardado o desde una llamada externa.
        nombreVisible = "Oponente automatico";
    }
}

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

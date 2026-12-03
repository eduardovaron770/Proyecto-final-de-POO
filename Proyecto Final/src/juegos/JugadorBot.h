#ifndef JUGADOR_BOT_H
#define JUGADOR_BOT_H

#include "Jugador.h"
#include <string>

class JugadorBot : public Jugador {
public:
    explicit JugadorBot(const std::string& nombreBot);
    virtual ~JugadorBot();

    virtual bool esBot() const override;
    virtual int decidirTurnoDomino(Domino& juego, int indiceJugador) override;
    virtual int decidirTurnoScrabble(Scrabble& juego, int indiceJugador) override;
};

#endif // JUGADOR_BOT_H



#ifndef JUGADOR_HUMANO_H
#define JUGADOR_HUMANO_H

#include "Jugador.h"
#include "../nucleo/Perfil.h"

class JugadorHumano : public Jugador {
private:
    const Perfil* perfilAsociado;

public:
    explicit JugadorHumano(const Perfil* perfil);
    virtual ~JugadorHumano();

    const Perfil* getPerfil() const;

    virtual bool esBot() const override;
    virtual int decidirTurnoDomino(Domino& juego, int indiceJugador) override;
    virtual int decidirTurnoScrabble(Scrabble& juego, int indiceJugador) override;
};

#endif // JUGADOR_HUMANO_H



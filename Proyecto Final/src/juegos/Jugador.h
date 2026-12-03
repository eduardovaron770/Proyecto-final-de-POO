#ifndef JUGADOR_H
#define JUGADOR_H

#include "../nucleo/Tipos.h"
#include <string>

class Domino;
class Scrabble;

class Jugador {
protected:
    std::string alias;
    std::string nombreVisible;
    TipoJugador tipo;
    int puntaje;

public:
    Jugador(const std::string& alias, TipoJugador tipo);
    virtual ~Jugador();

    const std::string& getAlias() const;
    const std::string& getNombreVisible() const;
    TipoJugador getTipo() const;
    int getPuntaje() const;

    void setPuntaje(int nuevoPuntaje);
    void sumarPuntaje(int delta);

    virtual bool esBot() const = 0;
    virtual int decidirTurnoDomino(Domino& juego, int indiceJugador) = 0;
    virtual int decidirTurnoScrabble(Scrabble& juego, int indiceJugador) = 0;
};

#endif // JUGADOR_H

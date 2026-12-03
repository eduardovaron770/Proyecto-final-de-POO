#include "JugadorHumano.h"
#include "../domino/Domino.h"
#include "../scrabble/Scrabble.h"

JugadorHumano::JugadorHumano(const Perfil* perfil)
    : Jugador(perfil != nullptr ? perfil->getAlias() : "Invitado", TipoJugador::HUMANO),
      perfilAsociado(perfil) {
    if (perfil != nullptr) nombreVisible = perfil->getNombre();
}

JugadorHumano::~JugadorHumano() {}

const Perfil* JugadorHumano::getPerfil() const {
    return perfilAsociado;
}

bool JugadorHumano::esBot() const {
    return false;
}

int JugadorHumano::decidirTurnoDomino(Domino& juego, int indiceJugador) {
    return juego.procesarTurnoHumano(indiceJugador);
}

int JugadorHumano::decidirTurnoScrabble(Scrabble& juego, int indiceJugador) {
    return juego.procesarTurnoHumano(indiceJugador);
}

#include "FabricaJuegos.h"
#include "../juegos/Juego.h"
#include "../domino/Domino.h"
#include "../scrabble/Scrabble.h"
#include "../scrabble/Diccionario.h"

Juego* FabricaJuegos::crearJuego(TipoJuego tipo, const Diccionario* diccionarioScrabble) {
    if (tipo == TipoJuego::DOMINO) {
        return new Domino();
    }
    if (tipo == TipoJuego::SCRABBLE) {
        return new Scrabble(diccionarioScrabble);
    }
    return nullptr;
}



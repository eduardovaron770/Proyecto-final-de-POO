#include "FabricaJuegos.h"

#include "../domino/Domino.h"
#include "../scrabble/Scrabble.h"

using namespace std;

FabricaJuegos::FabricaJuegos(const Diccionario* diccionario) : diccionario_(diccionario) {}

const Diccionario* FabricaJuegos::getDiccionario() const {
    return diccionario_;
}

Juego* FabricaJuegos::crear(TipoJuego tipo) const {
    switch (tipo) {
        case TipoJuego::DOMINO:   return new Domino();
        case TipoJuego::SCRABBLE: return new Scrabble(diccionario_);
    }
    return nullptr;
}

string FabricaJuegos::nombreJuego(TipoJuego tipo) {
    switch (tipo) {
        case TipoJuego::DOMINO:   return "Domino";
        case TipoJuego::SCRABBLE: return "Scrabble";
    }
    return "Desconocido";
}

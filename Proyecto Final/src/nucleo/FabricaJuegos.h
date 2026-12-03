#ifndef FABRICA_JUEGOS_H
#define FABRICA_JUEGOS_H

#include "Tipos.h"

class Juego;
class Diccionario;

class FabricaJuegos {
public:
    static Juego* crearJuego(TipoJuego tipo, const Diccionario* diccionarioScrabble);
};

#endif // FABRICA_JUEGOS_H



#ifndef FABRICA_JUEGOS_H
#define FABRICA_JUEGOS_H

#include <string>

#include "Tipos.h"

class Diccionario;
class Juego;

// Unico lugar que conoce las clases concretas Domino y Scrabble (patron Factory).
class FabricaJuegos {
public:
    // "diccionario" es una asociacion NO propietaria (se inyecta en cada Scrabble).
    explicit FabricaJuegos(const Diccionario* diccionario);

    const Diccionario* getDiccionario() const;

    // new Domino / new Scrabble. La PROPIEDAD pasa al llamador (SistemaConsola), que debe
    // liberarla con delete. Devuelve nullptr si el tipo no es valido.
    Juego* crear(TipoJuego tipo) const;

    static std::string nombreJuego(TipoJuego tipo);

private:
    const Diccionario* diccionario_;
};

#endif

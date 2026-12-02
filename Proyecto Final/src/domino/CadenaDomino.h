#ifndef CADENA_DOMINO_H
#define CADENA_DOMINO_H

#include <cstddef>
#include <string>
#include <vector>

#include "../nucleo/Tipos.h"
#include "FichaDomino.h"

// Fila lineal de fichas colocadas, de izquierda a derecha. Los dobles no ramifican.
class CadenaDomino {
public:
    bool isVacia() const;
    std::size_t getTamano() const;
    int getExtremoIzquierdo() const;    // -1 si la cadena esta vacia
    int getExtremoDerecho() const;      // -1 si la cadena esta vacia

    // Vacia: siempre true. En otro caso la ficha debe tener el valor del extremo elegido.
    bool puedeColocar(const FichaDomino& ficha, Extremo extremo) const;

    // Coloca la ficha orientandola para que los valores que se unen coincidan.
    // Devuelve false (sin modificar nada) si no se puede colocar.
    bool colocar(const FichaDomino& ficha, Extremo extremo);

    const std::vector<FichaDomino>& getFichas() const;

    // Restaura una cadena completa; exige que cada ficha empalme con la siguiente.
    bool restaurar(const std::vector<FichaDomino>& fichas);

private:
    std::vector<FichaDomino> fichas_;
};

#endif

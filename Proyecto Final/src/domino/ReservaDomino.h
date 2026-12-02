#ifndef RESERVA_DOMINO_H
#define RESERVA_DOMINO_H

#include <cstddef>
#include <deque>
#include <random>

#include "FichaDomino.h"

// Fichas sin repartir (pozo). El FRENTE de la cola es la proxima ficha que se roba.
class ReservaDomino {
public:
    void llenarCompleta();                          // las 28 fichas distintas, de [0|0] a [6|6]
    void mezclar(std::mt19937& generador);
    bool tomar(FichaDomino& salida);                // false si esta vacia
    bool isVacia() const;
    std::size_t getTamano() const;
    const std::deque<FichaDomino>& getFichas() const;
    bool restaurar(const std::deque<FichaDomino>& orden);

private:
    std::deque<FichaDomino> fichas_;
};

#endif

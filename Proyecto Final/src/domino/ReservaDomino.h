#ifndef RESERVA_DOMINO_H
#define RESERVA_DOMINO_H

#include "FichaDomino.h"
#include <vector>
#include <string>

class ReservaDomino {
private:
    std::vector<FichaDomino> fichas;

public:
    ReservaDomino();

    void limpiar();
    void inicializarJuegoCompleto();
    void barajar();

    bool estaVacia() const;
    size_t cantidad() const;
    bool robarFicha(FichaDomino& salida);

    const std::vector<FichaDomino>& obtenerFichas() const;
    std::string serializar() const;
    bool deserializar(const std::string& texto);
};

#endif // RESERVA_DOMINO_H



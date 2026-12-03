#ifndef MANO_DOMINO_H
#define MANO_DOMINO_H

#include "FichaDomino.h"
#include <vector>
#include <string>

class ManoDomino {
private:
    std::vector<FichaDomino> fichas;

public:
    ManoDomino();

    void limpiar();
    void agregarFicha(const FichaDomino& ficha);
    bool extraerFicha(size_t indice, FichaDomino& salida);
    const FichaDomino& obtenerFicha(size_t indice) const;

    size_t cantidad() const;
    bool estaVacia() const;
    int puntosTotales() const;
    bool tieneFichaJugable(int extremoIzq, int extremoDer, bool mesaVacia) const;
    std::vector<size_t> obtenerIndicesJugables(int extremoIzq, int extremoDer, bool mesaVacia) const;

    const std::vector<FichaDomino>& obtenerTodas() const;
    std::string aTextoNumerado() const;
    std::string aTextoSimple() const;
    std::string serializar() const;
    bool deserializar(const std::string& texto);
};

#endif // MANO_DOMINO_H



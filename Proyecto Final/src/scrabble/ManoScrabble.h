#ifndef MANO_SCRABBLE_H
#define MANO_SCRABBLE_H

#include "FichaScrabble.h"
#include "BolsaScrabble.h"
#include <vector>
#include <string>

class ManoScrabble {
private:
    std::vector<FichaScrabble> fichas;

public:
    static const size_t CAPACIDAD_MAXIMA = 7;

    ManoScrabble();

    void limpiar();
    bool agregarFicha(const FichaScrabble& ficha);
    void rellenarDesdeBolsa(BolsaScrabble& bolsa);

    size_t cantidad() const;
    bool estaVacia() const;
    int puntosTotales() const;

    bool puedeFormarSubconjunto(const std::vector<char>& letrasRequeridas) const;
    bool extraerPorLetras(const std::vector<char>& letrasRequeridas,
                          std::vector<FichaScrabble>& extraidas);
    bool extraerPorIndices(const std::vector<size_t>& indicesOrdenadosDesc,
                           std::vector<FichaScrabble>& extraidas);

    const std::vector<FichaScrabble>& obtenerTodas() const;
    std::string aTextoNumerado() const;
    std::string serializar() const;
    bool deserializar(const std::string& texto);
};

#endif // MANO_SCRABBLE_H



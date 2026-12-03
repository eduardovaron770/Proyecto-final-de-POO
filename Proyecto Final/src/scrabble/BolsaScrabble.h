#ifndef BOLSA_SCRABBLE_H
#define BOLSA_SCRABBLE_H

#include "FichaScrabble.h"
#include <vector>
#include <string>

class BolsaScrabble {
private:
    std::vector<FichaScrabble> fichas;

    void agregarCopias(char letra, int cantidad);

public:
    BolsaScrabble();

    void limpiar();
    void inicializarBolsaEstandar();
    void barajar();

    bool estaVacia() const;
    size_t cantidad() const;
    bool extraerFicha(FichaScrabble& salida);
    void devolverFichas(const std::vector<FichaScrabble>& devueltas);

    const std::vector<FichaScrabble>& obtenerFichas() const;
    std::string serializar() const;
    bool deserializar(const std::string& texto);
};

#endif // BOLSA_SCRABBLE_H



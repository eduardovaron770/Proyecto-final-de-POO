#ifndef CADENA_DOMINO_H
#define CADENA_DOMINO_H

#include "FichaDomino.h"
#include <deque>
#include <string>

class CadenaDomino {
private:
    std::deque<FichaDomino> cadena;

public:
    CadenaDomino();

    void limpiar();
    bool estaVacia() const;
    size_t longitud() const;

    int extremoIzquierdo() const;
    int extremoDerecho() const;

    bool puedeColocarIzquierda(const FichaDomino& ficha) const;
    bool puedeColocarDerecha(const FichaDomino& ficha) const;

    bool colocarIzquierda(const FichaDomino& ficha);
    bool colocarDerecha(const FichaDomino& ficha);

    int contarAparicionesNumero(int valor) const;
    const std::deque<FichaDomino>& obtenerFichas() const;
    std::string aTexto() const;
    std::string serializar() const;
    bool deserializar(const std::string& texto);
};

#endif // CADENA_DOMINO_H



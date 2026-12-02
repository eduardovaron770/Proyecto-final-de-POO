#ifndef MANO_DOMINO_H
#define MANO_DOMINO_H

#include <cstddef>
#include <string>
#include <vector>

#include "FichaDomino.h"

// Fichas en poder de un jugador. El ORDEN es parte del estado (se serializa tal cual).
class ManoDomino {
public:
    void agregar(const FichaDomino& ficha);                       // al final de la mano
    bool quitar(std::size_t indice, FichaDomino& salida);         // conserva el orden del resto
    const FichaDomino& getFicha(std::size_t indice) const;        // lanza std::out_of_range si no existe

    std::size_t getTamano() const;
    bool isVacia() const;
    int getSumaPuntos() const;
    const std::vector<FichaDomino>& getFichas() const;
    bool restaurar(const std::vector<FichaDomino>& fichas);

    std::string aTextoNumerado() const;   // "1) [a|b]   2) [c|d]"
    std::string aTextoSimple() const;     // "[a|b] [c|d]"  o  "(sin fichas)"

private:
    std::vector<FichaDomino> fichas_;
};

#endif

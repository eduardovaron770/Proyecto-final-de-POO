#ifndef FICHA_DOMINO_H
#define FICHA_DOMINO_H

#include <string>

class FichaDomino {
private:
    int ladoIzquierdo;
    int ladoDerecho;

public:
    FichaDomino();
    FichaDomino(int izquierdo, int derecho);

    int getIzquierdo() const;
    int getDerecho() const;

    int sumaPuntos() const;
    int maxValor() const;
    bool esDoble() const;
    bool contieneValor(int valor) const;
    FichaDomino invertida() const;
    bool esValida() const;

    bool operator==(const FichaDomino& otra) const;
    std::string aTexto() const;
    std::string serializar() const;
    static bool deserializar(const std::string& texto, FichaDomino& salida);
};

#endif // FICHA_DOMINO_H



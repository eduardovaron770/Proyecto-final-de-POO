#ifndef FICHA_DOMINO_H
#define FICHA_DOMINO_H

#include <string>

// Ficha de domino doble seis, con orientacion. [a|b] y [b|a] son la misma ficha logica.
class FichaDomino {
public:
    static constexpr int VALOR_MAXIMO = 6;

    FichaDomino();                                   // [0|0]
    FichaDomino(int izquierda, int derecha);         // valores fuera de 0..6 se reemplazan por 0

    int getIzquierda() const;
    int getDerecha() const;
    bool setIzquierda(int valor);                    // rechaza valores fuera de 0..6
    bool setDerecha(int valor);

    int getSuma() const;
    int getMayorValor() const;
    bool isDoble() const;
    bool tieneValor(int valor) const;
    FichaDomino invertida() const;
    bool mismaFicha(const FichaDomino& otra) const;  // igualdad ignorando la orientacion

    std::string aTexto() const;                      // "a-b" (formato de archivo)
    std::string aTextoVisible() const;               // "[a|b]" (pantalla)
    static bool desdeTexto(const std::string& texto, FichaDomino& salida);
    static bool isValorValido(int valor);

private:
    int izquierda_;
    int derecha_;
};

#endif

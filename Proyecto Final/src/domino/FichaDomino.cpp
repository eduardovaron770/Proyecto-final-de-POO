#include "FichaDomino.h"

using namespace std;

bool FichaDomino::isValorValido(int valor) {
    return valor >= 0 && valor <= VALOR_MAXIMO;
}

FichaDomino::FichaDomino() : izquierda_(0), derecha_(0) {}

FichaDomino::FichaDomino(int izquierda, int derecha)
    : izquierda_(isValorValido(izquierda) ? izquierda : 0),
      derecha_(isValorValido(derecha) ? derecha : 0) {}

int FichaDomino::getIzquierda() const {
    return izquierda_;
}

int FichaDomino::getDerecha() const {
    return derecha_;
}

bool FichaDomino::setIzquierda(int valor) {
    if (!isValorValido(valor)) {
        return false;
    }
    izquierda_ = valor;
    return true;
}

bool FichaDomino::setDerecha(int valor) {
    if (!isValorValido(valor)) {
        return false;
    }
    derecha_ = valor;
    return true;
}

int FichaDomino::getSuma() const {
    return izquierda_ + derecha_;
}

int FichaDomino::getMayorValor() const {
    return izquierda_ > derecha_ ? izquierda_ : derecha_;
}

bool FichaDomino::isDoble() const {
    return izquierda_ == derecha_;
}

bool FichaDomino::tieneValor(int valor) const {
    return izquierda_ == valor || derecha_ == valor;
}

FichaDomino FichaDomino::invertida() const {
    return FichaDomino(derecha_, izquierda_);
}

bool FichaDomino::mismaFicha(const FichaDomino& otra) const {
    return (izquierda_ == otra.izquierda_ && derecha_ == otra.derecha_) ||
           (izquierda_ == otra.derecha_ && derecha_ == otra.izquierda_);
}

string FichaDomino::aTexto() const {
    return to_string(izquierda_) + "-" + to_string(derecha_);
}

string FichaDomino::aTextoVisible() const {
    return "[" + to_string(izquierda_) + "|" + to_string(derecha_) + "]";
}

bool FichaDomino::desdeTexto(const string& texto, FichaDomino& salida) {
    if (texto.size() != 3 || texto[1] != '-') {
        return false;
    }
    if (texto[0] < '0' || texto[0] > '9' || texto[2] < '0' || texto[2] > '9') {
        return false;
    }
    int izquierda = texto[0] - '0';
    int derecha = texto[2] - '0';
    if (!isValorValido(izquierda) || !isValorValido(derecha)) {
        return false;
    }
    salida = FichaDomino(izquierda, derecha);
    return true;
}

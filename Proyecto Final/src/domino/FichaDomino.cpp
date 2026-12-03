#include "FichaDomino.h"
#include "../nucleo/Consola.h"
#include <sstream>

FichaDomino::FichaDomino() : ladoIzquierdo(0), ladoDerecho(0) {}

FichaDomino::FichaDomino(int izquierdo, int derecho)
    : ladoIzquierdo(izquierdo), ladoDerecho(derecho) {}

int FichaDomino::getIzquierdo() const {
    return ladoIzquierdo;
}

int FichaDomino::getDerecho() const {
    return ladoDerecho;
}

int FichaDomino::sumaPuntos() const {
    return ladoIzquierdo + ladoDerecho;
}

int FichaDomino::maxValor() const {
    return (ladoIzquierdo > ladoDerecho) ? ladoIzquierdo : ladoDerecho;
}

bool FichaDomino::esDoble() const {
    return ladoIzquierdo == ladoDerecho;
}

bool FichaDomino::contieneValor(int valor) const {
    return ladoIzquierdo == valor || ladoDerecho == valor;
}

FichaDomino FichaDomino::invertida() const {
    return FichaDomino(ladoDerecho, ladoIzquierdo);
}

bool FichaDomino::esValida() const {
    return ladoIzquierdo >= 0 && ladoIzquierdo <= 6 &&
           ladoDerecho >= 0 && ladoDerecho <= 6;
}

bool FichaDomino::operator==(const FichaDomino& otra) const {
    return (ladoIzquierdo == otra.ladoIzquierdo && ladoDerecho == otra.ladoDerecho) ||
           (ladoIzquierdo == otra.ladoDerecho && ladoDerecho == otra.ladoIzquierdo);
}

std::string FichaDomino::aTexto() const {
    std::ostringstream oss;
    oss << "[" << ladoIzquierdo << "|" << ladoDerecho << "]";
    return oss.str();
}

std::string FichaDomino::serializar() const {
    std::ostringstream oss;
    oss << ladoIzquierdo << "-" << ladoDerecho;
    return oss.str();
}

bool FichaDomino::deserializar(const std::string& texto, FichaDomino& salida) {
    std::vector<std::string> partes = Consola::dividir(Consola::recortarEspacios(texto), '-');
    if (partes.size() != 2) {
        return false;
    }

    int izq = 0;
    int der = 0;
    if (!Consola::esEnteroValido(partes[0], izq) ||
        !Consola::esEnteroValido(partes[1], der)) {
        return false;
    }

    FichaDomino candidata(izq, der);
    if (!candidata.esValida()) {
        return false;
    }

    salida = candidata;
    return true;
}



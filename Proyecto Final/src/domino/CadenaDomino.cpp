#include "CadenaDomino.h"
#include "../nucleo/Consola.h"
#include <sstream>
#include <vector>

CadenaDomino::CadenaDomino() {}

void CadenaDomino::limpiar() {
    cadena.clear();
}

bool CadenaDomino::estaVacia() const {
    return cadena.empty();
}

size_t CadenaDomino::longitud() const {
    return cadena.size();
}

int CadenaDomino::extremoIzquierdo() const {
    if (cadena.empty()) {
        return -1;
    }
    return cadena.front().getIzquierdo();
}

int CadenaDomino::extremoDerecho() const {
    if (cadena.empty()) {
        return -1;
    }
    return cadena.back().getDerecho();
}

bool CadenaDomino::puedeColocarIzquierda(const FichaDomino& ficha) const {
    if (cadena.empty()) {
        return true;
    }
    return ficha.contieneValor(extremoIzquierdo());
}

bool CadenaDomino::puedeColocarDerecha(const FichaDomino& ficha) const {
    if (cadena.empty()) {
        return true;
    }
    return ficha.contieneValor(extremoDerecho());
}

bool CadenaDomino::colocarIzquierda(const FichaDomino& ficha) {
    if (cadena.empty()) {
        cadena.push_front(ficha);
        return true;
    }

    int objetivo = extremoIzquierdo();
    if (ficha.getDerecho() == objetivo) {
        cadena.push_front(ficha);
        return true;
    }
    if (ficha.getIzquierdo() == objetivo) {
        cadena.push_front(ficha.invertida());
        return true;
    }
    return false;
}

bool CadenaDomino::colocarDerecha(const FichaDomino& ficha) {
    if (cadena.empty()) {
        cadena.push_back(ficha);
        return true;
    }

    int objetivo = extremoDerecho();
    if (ficha.getIzquierdo() == objetivo) {
        cadena.push_back(ficha);
        return true;
    }
    if (ficha.getDerecho() == objetivo) {
        cadena.push_back(ficha.invertida());
        return true;
    }
    return false;
}

int CadenaDomino::contarAparicionesNumero(int valor) const {
    int conteo = 0;
    for (size_t i = 0; i < cadena.size(); ++i) {
        if (cadena[i].getIzquierdo() == valor) {
            conteo += 1;
        }
        if (cadena[i].getDerecho() == valor) {
            conteo += 1;
        }
    }
    return conteo;
}

const std::deque<FichaDomino>& CadenaDomino::obtenerFichas() const {
    return cadena;
}

std::string CadenaDomino::aTexto() const {
    if (cadena.empty()) {
        return "(Mesa vacia)";
    }
    std::ostringstream oss;
    for (size_t i = 0; i < cadena.size(); ++i) {
        oss << cadena[i].aTexto();
    }
    return oss.str();
}

std::string CadenaDomino::serializar() const {
    if (cadena.empty()) {
        return "VACIO";
    }
    std::ostringstream oss;
    for (size_t i = 0; i < cadena.size(); ++i) {
        if (i > 0) {
            oss << ",";
        }
        oss << cadena[i].serializar();
    }
    return oss.str();
}

bool CadenaDomino::deserializar(const std::string& texto) {
    limpiar();
    std::string limpio = Consola::recortarEspacios(texto);
    if (limpio == "VACIO") {
        return true;
    }
    if (limpio.empty()) {
        return false;
    }

    std::vector<std::string> tokens = Consola::dividir(limpio, ',');
    for (size_t i = 0; i < tokens.size(); ++i) {
        FichaDomino ficha;
        if (!FichaDomino::deserializar(tokens[i], ficha)) {
            limpiar();
            return false;
        }

        if (!cadena.empty() && cadena.back().getDerecho() != ficha.getIzquierdo()) {
            limpiar();
            return false;
        }
        cadena.push_back(ficha);
    }
    return true;
}



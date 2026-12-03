#include "ManoDomino.h"
#include "../nucleo/Consola.h"
#include <sstream>

ManoDomino::ManoDomino() {}

void ManoDomino::limpiar() {
    fichas.clear();
}

void ManoDomino::agregarFicha(const FichaDomino& ficha) {
    fichas.push_back(ficha);
}

bool ManoDomino::extraerFicha(size_t indice, FichaDomino& salida) {
    if (indice >= fichas.size()) {
        return false;
    }
    salida = fichas[indice];
    fichas.erase(fichas.begin() + static_cast<long>(indice));
    return true;
}

const FichaDomino& ManoDomino::obtenerFicha(size_t indice) const {
    return fichas[indice];
}

size_t ManoDomino::cantidad() const {
    return fichas.size();
}

bool ManoDomino::estaVacia() const {
    return fichas.empty();
}

int ManoDomino::puntosTotales() const {
    int total = 0;
    for (size_t i = 0; i < fichas.size(); ++i) {
        total += fichas[i].sumaPuntos();
    }
    return total;
}

bool ManoDomino::tieneFichaJugable(int extremoIzq, int extremoDer, bool mesaVacia) const {
    if (mesaVacia) {
        return !fichas.empty();
    }
    for (size_t i = 0; i < fichas.size(); ++i) {
        if (fichas[i].contieneValor(extremoIzq) || fichas[i].contieneValor(extremoDer)) {
            return true;
        }
    }
    return false;
}

std::vector<size_t> ManoDomino::obtenerIndicesJugables(
    int extremoIzq, int extremoDer, bool mesaVacia) const {
    std::vector<size_t> indices;
    for (size_t i = 0; i < fichas.size(); ++i) {
        if (mesaVacia ||
            fichas[i].contieneValor(extremoIzq) ||
            fichas[i].contieneValor(extremoDer)) {
            indices.push_back(i);
        }
    }
    return indices;
}

const std::vector<FichaDomino>& ManoDomino::obtenerTodas() const {
    return fichas;
}

std::string ManoDomino::aTextoNumerado() const {
    if (fichas.empty()) {
        return "(Sin fichas)";
    }
    std::ostringstream oss;
    for (size_t i = 0; i < fichas.size(); ++i) {
        if (i > 0) {
            oss << "  ";
        }
        oss << (i + 1) << ":" << fichas[i].aTexto();
    }
    return oss.str();
}

std::string ManoDomino::aTextoSimple() const {
    if (fichas.empty()) {
        return "(Sin fichas)";
    }
    std::ostringstream oss;
    for (size_t i = 0; i < fichas.size(); ++i) {
        if (i > 0) {
            oss << " ";
        }
        oss << fichas[i].aTexto();
    }
    return oss.str();
}

std::string ManoDomino::serializar() const {
    if (fichas.empty()) {
        return "VACIO";
    }
    std::ostringstream oss;
    for (size_t i = 0; i < fichas.size(); ++i) {
        if (i > 0) {
            oss << ",";
        }
        oss << fichas[i].serializar();
    }
    return oss.str();
}

bool ManoDomino::deserializar(const std::string& texto) {
    limpiar();
    std::string limpio = Consola::recortarEspacios(texto);
    if (limpio == "VACIO" || limpio.empty()) {
        return limpio == "VACIO";
    }

    std::vector<std::string> tokens = Consola::dividir(limpio, ',');
    for (size_t i = 0; i < tokens.size(); ++i) {
        FichaDomino ficha;
        if (!FichaDomino::deserializar(tokens[i], ficha)) {
            limpiar();
            return false;
        }
        fichas.push_back(ficha);
    }
    return true;
}



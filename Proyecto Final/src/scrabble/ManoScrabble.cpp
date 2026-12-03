#include "ManoScrabble.h"
#include "../nucleo/Consola.h"
#include <sstream>
#include <cctype>

ManoScrabble::ManoScrabble() {}

void ManoScrabble::limpiar() {
    fichas.clear();
}

bool ManoScrabble::agregarFicha(const FichaScrabble& ficha) {
    if (fichas.size() >= CAPACIDAD_MAXIMA) {
        return false;
    }
    fichas.push_back(ficha);
    return true;
}

void ManoScrabble::rellenarDesdeBolsa(BolsaScrabble& bolsa) {
    while (fichas.size() < CAPACIDAD_MAXIMA && !bolsa.estaVacia()) {
        FichaScrabble robada;
        if (bolsa.extraerFicha(robada)) {
            fichas.push_back(robada);
        }
    }
}

size_t ManoScrabble::cantidad() const {
    return fichas.size();
}

bool ManoScrabble::estaVacia() const {
    return fichas.empty();
}

int ManoScrabble::puntosTotales() const {
    int total = 0;
    for (size_t i = 0; i < fichas.size(); ++i) {
        total += fichas[i].getPuntos();
    }
    return total;
}

bool ManoScrabble::puedeFormarSubconjunto(const std::vector<char>& letrasRequeridas) const {
    if (letrasRequeridas.size() > fichas.size()) {
        return false;
    }

    std::vector<bool> usada(fichas.size(), false);
    for (size_t r = 0; r < letrasRequeridas.size(); ++r) {
        char req = static_cast<char>(
            std::toupper(static_cast<unsigned char>(letrasRequeridas[r]))
        );
        bool encontrada = false;
        for (size_t i = 0; i < fichas.size(); ++i) {
            if (!usada[i] && fichas[i].getLetra() == req) {
                usada[i] = true;
                encontrada = true;
                break;
            }
        }
        if (!encontrada) {
            return false;
        }
    }
    return true;
}

bool ManoScrabble::extraerPorLetras(const std::vector<char>& letrasRequeridas,
                                    std::vector<FichaScrabble>& extraidas) {
    if (!puedeFormarSubconjunto(letrasRequeridas)) {
        return false;
    }

    extraidas.clear();
    for (size_t r = 0; r < letrasRequeridas.size(); ++r) {
        char req = static_cast<char>(
            std::toupper(static_cast<unsigned char>(letrasRequeridas[r]))
        );
        for (size_t i = 0; i < fichas.size(); ++i) {
            if (fichas[i].getLetra() == req) {
                extraidas.push_back(fichas[i]);
                fichas.erase(fichas.begin() + static_cast<long>(i));
                break;
            }
        }
    }
    return true;
}

bool ManoScrabble::extraerPorIndices(const std::vector<size_t>& indicesOrdenadosDesc,
                                     std::vector<FichaScrabble>& extraidas) {
    extraidas.clear();
    for (size_t i = 0; i < indicesOrdenadosDesc.size(); ++i) {
        size_t idx = indicesOrdenadosDesc[i];
        if (idx >= fichas.size()) {
            return false;
        }
        extraidas.push_back(fichas[idx]);
        fichas.erase(fichas.begin() + static_cast<long>(idx));
    }
    return true;
}

const std::vector<FichaScrabble>& ManoScrabble::obtenerTodas() const {
    return fichas;
}

std::string ManoScrabble::aTextoNumerado() const {
    if (fichas.empty()) {
        return "(Atril vacio)";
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

std::string ManoScrabble::serializar() const {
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

bool ManoScrabble::deserializar(const std::string& texto) {
    limpiar();
    std::string limpio = Consola::recortarEspacios(texto);
    if (limpio == "VACIO") {
        return true;
    }
    if (limpio.empty()) {
        return false;
    }

    std::vector<std::string> tokens = Consola::dividir(limpio, ',');
    if (tokens.size() > CAPACIDAD_MAXIMA) {
        return false;
    }

    for (size_t i = 0; i < tokens.size(); ++i) {
        FichaScrabble ficha;
        if (!FichaScrabble::deserializar(tokens[i], ficha)) {
            limpiar();
            return false;
        }
        fichas.push_back(ficha);
    }
    return true;
}



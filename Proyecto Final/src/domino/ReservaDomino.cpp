#include "ReservaDomino.h"
#include "../nucleo/Consola.h"
#include <algorithm>
#include <random>
#include <chrono>
#include <sstream>

ReservaDomino::ReservaDomino() {}

void ReservaDomino::limpiar() {
    fichas.clear();
}

void ReservaDomino::inicializarJuegoCompleto() {
    limpiar();
    for (int i = 0; i <= 6; ++i) {
        for (int j = i; j <= 6; ++j) {
            fichas.push_back(FichaDomino(i, j));
        }
    }
}

void ReservaDomino::barajar() {
    unsigned seed = static_cast<unsigned>(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
    std::mt19937 generador(seed);
    std::shuffle(fichas.begin(), fichas.end(), generador);
}

bool ReservaDomino::estaVacia() const {
    return fichas.empty();
}

size_t ReservaDomino::cantidad() const {
    return fichas.size();
}

bool ReservaDomino::robarFicha(FichaDomino& salida) {
    if (fichas.empty()) {
        return false;
    }
    salida = fichas.back();
    fichas.pop_back();
    return true;
}

const std::vector<FichaDomino>& ReservaDomino::obtenerFichas() const {
    return fichas;
}

std::string ReservaDomino::serializar() const {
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

bool ReservaDomino::deserializar(const std::string& texto) {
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
        fichas.push_back(ficha);
    }
    return true;
}



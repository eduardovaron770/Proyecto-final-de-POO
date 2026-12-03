#include "BolsaScrabble.h"
#include "../nucleo/Consola.h"
#include <algorithm>
#include <random>
#include <chrono>
#include <sstream>

BolsaScrabble::BolsaScrabble() {}

void BolsaScrabble::limpiar() {
    fichas.clear();
}

void BolsaScrabble::agregarCopias(char letra, int cantidad) {
    int puntos = FichaScrabble::obtenerPuntosPorLetra(letra);
    for (int i = 0; i < cantidad; ++i) {
        fichas.push_back(FichaScrabble(letra, puntos));
    }
}

void BolsaScrabble::inicializarBolsaEstandar() {
    limpiar();
    // Distribucion exacta de 96 fichas de letras (A-Z) segun Anexo A
    agregarCopias('A', 12);
    agregarCopias('E', 12);
    agregarCopias('O', 9);
    agregarCopias('I', 6);
    agregarCopias('S', 6);
    agregarCopias('N', 5);
    agregarCopias('L', 4);
    agregarCopias('R', 5);
    agregarCopias('U', 5);
    agregarCopias('T', 4);
    agregarCopias('D', 5);
    agregarCopias('G', 2);
    agregarCopias('C', 4);
    agregarCopias('B', 2);
    agregarCopias('M', 2);
    agregarCopias('P', 2);
    agregarCopias('H', 2);
    agregarCopias('F', 1);
    agregarCopias('V', 1);
    agregarCopias('Y', 1);
    agregarCopias('Q', 1);
    agregarCopias('J', 1);
    agregarCopias('X', 1);
    agregarCopias('Z', 1);
    agregarCopias('K', 1);
    agregarCopias('W', 1);
}

void BolsaScrabble::barajar() {
    unsigned seed = static_cast<unsigned>(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
    std::mt19937 generador(seed);
    std::shuffle(fichas.begin(), fichas.end(), generador);
}

bool BolsaScrabble::estaVacia() const {
    return fichas.empty();
}

size_t BolsaScrabble::cantidad() const {
    return fichas.size();
}

bool BolsaScrabble::extraerFicha(FichaScrabble& salida) {
    if (fichas.empty()) {
        return false;
    }
    salida = fichas.back();
    fichas.pop_back();
    return true;
}

void BolsaScrabble::devolverFichas(const std::vector<FichaScrabble>& devueltas) {
    for (size_t i = 0; i < devueltas.size(); ++i) {
        fichas.push_back(devueltas[i]);
    }
    barajar();
}

const std::vector<FichaScrabble>& BolsaScrabble::obtenerFichas() const {
    return fichas;
}

std::string BolsaScrabble::serializar() const {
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

bool BolsaScrabble::deserializar(const std::string& texto) {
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
        FichaScrabble ficha;
        if (!FichaScrabble::deserializar(tokens[i], ficha)) {
            limpiar();
            return false;
        }
        fichas.push_back(ficha);
    }
    return true;
}



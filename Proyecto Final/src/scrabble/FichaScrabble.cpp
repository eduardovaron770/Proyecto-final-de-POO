#include "FichaScrabble.h"
#include "../nucleo/Consola.h"
#include <cctype>
#include <sstream>

FichaScrabble::FichaScrabble() : letra('\0'), puntos(0) {}

FichaScrabble::FichaScrabble(char letra, int puntos)
    : letra(static_cast<char>(std::toupper(static_cast<unsigned char>(letra)))),
      puntos(puntos) {}

char FichaScrabble::getLetra() const {
    return letra;
}

int FichaScrabble::getPuntos() const {
    return puntos;
}

bool FichaScrabble::esValida() const {
    return letra >= 'A' && letra <= 'Z' &&
           puntos == obtenerPuntosPorLetra(letra);
}

int FichaScrabble::obtenerPuntosPorLetra(char letra) {
    char c = static_cast<char>(std::toupper(static_cast<unsigned char>(letra)));
    // Valores exactos segun Anexo A del enunciado academico
    switch (c) {
        case 'A': case 'E': case 'I': case 'O': case 'U':
        case 'L': case 'N': case 'R': case 'S': case 'T':
            return 1;
        case 'D': case 'G':
            return 2;
        case 'B': case 'C': case 'M': case 'P':
            return 3;
        case 'F': case 'H': case 'V': case 'Y':
            return 4;
        case 'Q':
            return 5;
        case 'J': case 'K': case 'W': case 'X':
            return 8;
        case 'Z':
            return 10;
        default:
            return 0;
    }
}

std::string FichaScrabble::aTexto() const {
    std::ostringstream oss;
    oss << "[" << letra << "(" << puntos << ")]";
    return oss.str();
}

std::string FichaScrabble::serializar() const {
    std::ostringstream oss;
    oss << letra << ":" << puntos;
    return oss.str();
}

bool FichaScrabble::deserializar(const std::string& texto, FichaScrabble& salida) {
    std::vector<std::string> partes = Consola::dividir(Consola::recortarEspacios(texto), ':');
    if (partes.size() != 2 || partes[0].size() != 1) {
        return false;
    }

    char l = static_cast<char>(std::toupper(static_cast<unsigned char>(partes[0][0])));
    int pts = 0;
    if (!Consola::esEnteroValido(partes[1], pts)) {
        return false;
    }

    FichaScrabble candidata(l, pts);
    if (!candidata.esValida()) {
        return false;
    }

    salida = candidata;
    return true;
}



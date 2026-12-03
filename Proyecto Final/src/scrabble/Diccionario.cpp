#include "Diccionario.h"
#include "../nucleo/Consola.h"
#include <fstream>
#include <cctype>

Diccionario::Diccionario() {}

void Diccionario::limpiar() {
    palabras.clear();
}

bool Diccionario::cargarDesdeArchivo(const std::string& rutaArchivo) {
    std::ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) {
        return false;
    }

    limpiar();
    std::string linea;
    while (std::getline(archivo, linea)) {
        std::string limpia = Consola::aMayusculas(Consola::recortarEspacios(linea));
        if (limpia.size() < 2 || limpia.size() > 10) {
            continue;
        }

        bool soloLetras = true;
        for (size_t i = 0; i < limpia.size(); ++i) {
            char c = limpia[i];
            if (c < 'A' || c > 'Z') {
                soloLetras = false;
                break;
            }
        }

        if (soloLetras) {
            palabras.insert(limpia);
        }
    }

    archivo.close();
    return !palabras.empty();
}

bool Diccionario::contienePalabra(const std::string& palabra) const {
    std::string buscada = Consola::aMayusculas(Consola::recortarEspacios(palabra));
    return palabras.find(buscada) != palabras.end();
}

size_t Diccionario::cantidadPalabras() const {
    return palabras.size();
}

bool Diccionario::estaVacio() const {
    return palabras.empty();
}

std::vector<std::string> Diccionario::obtenerPalabras() const {
    return std::vector<std::string>(palabras.begin(), palabras.end());
}

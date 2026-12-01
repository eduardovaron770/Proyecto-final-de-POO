#include "Diccionario.h"

#include <fstream>

using namespace std;

Diccionario::Diccionario() : palabras_(), cargado_(false), ignoradas_(0) {}

bool Diccionario::cargar(const string& ruta, string& error) {
    palabras_.clear();
    cargado_ = false;
    ignoradas_ = 0;

    ifstream archivo(ruta.c_str());
    if (!archivo.good()) {
        error = "No se pudo abrir el diccionario en '" + ruta + "'.";
        return false;
    }

    string linea;
    while (getline(archivo, linea)) {
        string palabra;
        bool valida = true;
        for (size_t i = 0; i < linea.size(); ++i) {
            char caracter = linea[i];
            if (caracter == '\r' || caracter == ' ' || caracter == '\t') {
                continue;   // se descartan espacios y fin de linea de Windows
            }
            if (caracter >= 'a' && caracter <= 'z') {
                caracter = static_cast<char>(caracter - 'a' + 'A');
            }
            if (caracter < 'A' || caracter > 'Z') {
                valida = false;
                break;
            }
            palabra += caracter;
        }
        if (valida && !palabra.empty()) {
            palabras_.insert(palabra);
        } else if (!linea.empty()) {
            ++ignoradas_;
        }
    }

    if (palabras_.empty()) {
        error = "El diccionario '" + ruta + "' no contiene palabras validas (A-Z).";
        return false;
    }
    cargado_ = true;
    return true;
}

bool Diccionario::contiene(const string& palabraMayusculas) const {
    return palabras_.find(palabraMayusculas) != palabras_.end();
}

bool Diccionario::isCargado() const {
    return cargado_;
}

size_t Diccionario::getTamano() const {
    return palabras_.size();
}

size_t Diccionario::getLineasIgnoradas() const {
    return ignoradas_;
}

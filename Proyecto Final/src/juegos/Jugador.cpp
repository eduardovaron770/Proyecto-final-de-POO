#include "Jugador.h"

using namespace std;

Jugador::Jugador(const string& identificador, const string& nombre)
    : identificador_(identificador), nombre_(nombre) {}

Jugador::~Jugador() {}

const string& Jugador::getIdentificador() const {
    return identificador_;
}

bool Jugador::setIdentificador(const string& identificador) {
    if (identificador.empty()) {
        return false;
    }
    identificador_ = identificador;
    return true;
}

const string& Jugador::getNombre() const {
    return nombre_;
}

bool Jugador::setNombre(const string& nombre) {
    if (nombre.empty()) {
        return false;
    }
    nombre_ = nombre;
    return true;
}

string Jugador::getClave() const {
    return string(1, getTipoSerializado()) + ":" + identificador_;
}

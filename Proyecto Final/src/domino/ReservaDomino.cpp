#include "ReservaDomino.h"

#include <algorithm>

using namespace std;

void ReservaDomino::llenarCompleta() {
    fichas_.clear();
    for (int izquierda = 0; izquierda <= FichaDomino::VALOR_MAXIMO; ++izquierda) {
        for (int derecha = izquierda; derecha <= FichaDomino::VALOR_MAXIMO; ++derecha) {
            fichas_.push_back(FichaDomino(izquierda, derecha));
        }
    }
}

void ReservaDomino::mezclar(mt19937& generador) {
    shuffle(fichas_.begin(), fichas_.end(), generador);
}

bool ReservaDomino::tomar(FichaDomino& salida) {
    if (fichas_.empty()) {
        return false;
    }
    salida = fichas_.front();
    fichas_.pop_front();
    return true;
}

bool ReservaDomino::isVacia() const {
    return fichas_.empty();
}

size_t ReservaDomino::getTamano() const {
    return fichas_.size();
}

const deque<FichaDomino>& ReservaDomino::getFichas() const {
    return fichas_;
}

bool ReservaDomino::restaurar(const deque<FichaDomino>& orden) {
    fichas_ = orden;
    return true;
}

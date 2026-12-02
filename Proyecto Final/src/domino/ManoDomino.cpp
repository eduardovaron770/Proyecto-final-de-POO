#include "ManoDomino.h"

using namespace std;

void ManoDomino::agregar(const FichaDomino& ficha) {
    fichas_.push_back(ficha);
}

bool ManoDomino::quitar(size_t indice, FichaDomino& salida) {
    if (indice >= fichas_.size()) {
        return false;
    }
    salida = fichas_[indice];
    fichas_.erase(fichas_.begin() + static_cast<vector<FichaDomino>::difference_type>(indice));
    return true;
}

const FichaDomino& ManoDomino::getFicha(size_t indice) const {
    return fichas_.at(indice);
}

size_t ManoDomino::getTamano() const {
    return fichas_.size();
}

bool ManoDomino::isVacia() const {
    return fichas_.empty();
}

int ManoDomino::getSumaPuntos() const {
    int total = 0;
    for (size_t i = 0; i < fichas_.size(); ++i) {
        total += fichas_[i].getSuma();
    }
    return total;
}

const vector<FichaDomino>& ManoDomino::getFichas() const {
    return fichas_;
}

bool ManoDomino::restaurar(const vector<FichaDomino>& fichas) {
    fichas_ = fichas;
    return true;
}

string ManoDomino::aTextoNumerado() const {
    if (fichas_.empty()) {
        return "(sin fichas)";
    }
    string texto;
    for (size_t i = 0; i < fichas_.size(); ++i) {
        if (i > 0) {
            texto += "   ";
        }
        texto += to_string(i + 1) + ") " + fichas_[i].aTextoVisible();
    }
    return texto;
}

string ManoDomino::aTextoSimple() const {
    if (fichas_.empty()) {
        return "(sin fichas)";
    }
    string texto;
    for (size_t i = 0; i < fichas_.size(); ++i) {
        if (i > 0) {
            texto += " ";
        }
        texto += fichas_[i].aTextoVisible();
    }
    return texto;
}

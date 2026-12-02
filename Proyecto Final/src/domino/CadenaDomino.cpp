#include "CadenaDomino.h"

using namespace std;

bool CadenaDomino::isVacia() const {
    return fichas_.empty();
}

size_t CadenaDomino::getTamano() const {
    return fichas_.size();
}

int CadenaDomino::getExtremoIzquierdo() const {
    return fichas_.empty() ? -1 : fichas_.front().getIzquierda();
}

int CadenaDomino::getExtremoDerecho() const {
    return fichas_.empty() ? -1 : fichas_.back().getDerecha();
}

bool CadenaDomino::puedeColocar(const FichaDomino& ficha, Extremo extremo) const {
    if (fichas_.empty()) {
        return true;
    }
    if (extremo == Extremo::IZQUIERDO) {
        return ficha.tieneValor(getExtremoIzquierdo());
    }
    return ficha.tieneValor(getExtremoDerecho());
}

bool CadenaDomino::colocar(const FichaDomino& ficha, Extremo extremo) {
    if (!puedeColocar(ficha, extremo)) {
        return false;
    }
    if (fichas_.empty()) {
        fichas_.push_back(ficha);
        return true;
    }
    if (extremo == Extremo::DERECHO) {
        // La ficha nueva debe tener a su izquierda el valor del extremo derecho.
        FichaDomino orientada =
            (ficha.getIzquierda() == getExtremoDerecho()) ? ficha : ficha.invertida();
        fichas_.push_back(orientada);
    } else {
        // La ficha nueva debe tener a su derecha el valor del extremo izquierdo.
        FichaDomino orientada =
            (ficha.getDerecha() == getExtremoIzquierdo()) ? ficha : ficha.invertida();
        fichas_.insert(fichas_.begin(), orientada);
    }
    return true;
}

const vector<FichaDomino>& CadenaDomino::getFichas() const {
    return fichas_;
}

bool CadenaDomino::restaurar(const vector<FichaDomino>& fichas) {
    for (size_t i = 0; i + 1 < fichas.size(); ++i) {
        if (fichas[i].getDerecha() != fichas[i + 1].getIzquierda()) {
            return false;
        }
    }
    fichas_ = fichas;
    return true;
}

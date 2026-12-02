#include "Perfil.h"

#include "RegistroJugadores.h"

using namespace std;

Perfil::Perfil(const string& id, const string& nombre)
    : id_(id), nombre_(nombre), resumenes_() {
    resumenes_[TipoJuego::DOMINO] = ResumenJuego();
    resumenes_[TipoJuego::SCRABBLE] = ResumenJuego();
}

const string& Perfil::getId() const {
    return id_;
}

const string& Perfil::getNombre() const {
    return nombre_;
}

bool Perfil::setNombre(const string& nombre) {
    if (!RegistroJugadores::nombreValido(nombre)) {
        return false;
    }
    nombre_ = nombre;
    return true;
}

const ResumenJuego& Perfil::getResumen(TipoJuego juego) const {
    return resumenes_.at(juego);
}

void Perfil::registrarResultado(TipoJuego juego, Veredicto veredicto) {
    ResumenJuego& resumen = resumenes_[juego];
    resumen.terminadas++;
    switch (veredicto) {
        case Veredicto::VICTORIA: resumen.victorias++; break;
        case Veredicto::EMPATE:   resumen.empates++;   break;
        case Veredicto::DERROTA:  resumen.derrotas++;  break;
    }
}

bool Perfil::fijarResumen(TipoJuego juego, const ResumenJuego& resumen) {
    if (resumen.terminadas < 0 || resumen.victorias < 0 || resumen.empates < 0 ||
        resumen.derrotas < 0 || !resumen.isCoherente()) {
        return false;
    }
    resumenes_[juego] = resumen;
    return true;
}

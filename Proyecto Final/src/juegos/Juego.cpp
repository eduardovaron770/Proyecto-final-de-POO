#include "Juego.h"

#include "../nucleo/Consola.h"
#include "Jugador.h"

using namespace std;

Juego::Juego() : jugadores_(), turno_(0), pasesConsecutivos_(0), terminada_(false) {}

Juego::~Juego() {
    for (size_t i = 0; i < jugadores_.size(); ++i) {
        delete jugadores_[i];   // destructor virtual de Jugador
        jugadores_[i] = nullptr;
    }
    jugadores_.clear();
}

bool Juego::agregarJugador(Jugador* jugador, string& error) {
    if (jugador == nullptr) {
        error = "Jugador nulo.";
        return false;
    }
    if (jugadores_.size() >= MAX_JUGADORES) {
        error = "La partida ya tiene el maximo de " + to_string(MAX_JUGADORES) + " jugadores.";
        return false;
    }
    if (!jugador->admiteJuego(getTipo())) {
        error = jugador->getNombre() + " no puede participar en " + getNombre() + ".";
        return false;
    }
    for (size_t i = 0; i < jugadores_.size(); ++i) {
        if (jugadores_[i]->getClave() == jugador->getClave()) {
            error = jugador->getNombre() + " ya esta en la partida.";
            return false;
        }
    }
    jugadores_.push_back(jugador);   // desde aqui Juego es el propietario
    return true;
}

const vector<Jugador*>& Juego::getJugadores() const {
    return jugadores_;
}

size_t Juego::getCantidadJugadores() const {
    return jugadores_.size();
}

Jugador* Juego::getJugadorActual() const {
    if (jugadores_.empty() || turno_ >= jugadores_.size()) {
        return nullptr;
    }
    return jugadores_[turno_];
}

size_t Juego::getTurno() const {
    return turno_;
}

bool Juego::setTurno(size_t turno) {
    if (turno >= jugadores_.size()) {
        return false;
    }
    turno_ = turno;
    return true;
}

int Juego::getPasesConsecutivos() const {
    return pasesConsecutivos_;
}

// Durante la partida el contador PUEDE llegar a N (todos pasaron: la partida termina por
// bloqueo/pases consecutivos), por eso aqui el limite es pases <= N.
bool Juego::setPasesConsecutivos(int pases) {
    if (pases < 0) {
        return false;
    }
    if (!jugadores_.empty() && static_cast<size_t>(pases) > jugadores_.size()) {
        return false;
    }
    pasesConsecutivos_ = pases;
    return true;
}

bool Juego::isTerminada() const {
    return terminada_;
}

void Juego::setTerminada(bool terminada) {
    terminada_ = terminada;
}

// Una partida solo se guarda al inicio de un turno y una partida terminada nunca se guarda,
// por lo que un estado recuperable cumple pases < N (distinto del limite de setPases...).
bool Juego::restaurarEstadoComun(size_t turno, int pases) {
    if (turno >= jugadores_.size() || pases < 0 ||
        static_cast<size_t>(pases) >= jugadores_.size()) {
        return false;
    }
    turno_ = turno;
    pasesConsecutivos_ = pases;
    terminada_ = false;
    return true;
}

void Juego::presentarTurno(Consola& consola) {
    Jugador* jugador = getJugadorActual();
    if (jugador == nullptr) {
        return;
    }
    jugador->confirmarInicioTurno(consola);
    mostrarEstadoPublico(consola);
    jugador->mostrarManoPrivada(consola, describirManoActual());
}

ComandoTurno Juego::solicitarComando(Consola& consola) {
    Jugador* jugador = getJugadorActual();
    if (jugador == nullptr) {
        return ComandoTurno::ABANDONAR;
    }
    return jugador->elegirComandoPrevio(consola);
}

bool Juego::isDisponible(string& /*motivo*/) const {
    return true;
}

bool Juego::puedeIniciar(string& motivo) const {
    if (jugadores_.size() < MIN_JUGADORES) {
        motivo = "Se requieren al menos " + to_string(MIN_JUGADORES) + " jugadores.";
        return false;
    }
    return true;
}

void Juego::avanzarTurno() {
    if (!jugadores_.empty()) {
        turno_ = (turno_ + 1) % jugadores_.size();
    }
}

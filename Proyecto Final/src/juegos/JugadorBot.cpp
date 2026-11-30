#include "JugadorBot.h"

using namespace std;

JugadorBot::JugadorBot(int numero)
    : Jugador("BOT" + to_string(numero < 1 ? 1 : numero),
              "Bot " + to_string(numero < 1 ? 1 : numero)),
      numero_(numero < 1 ? 1 : numero) {}

JugadorBot::~JugadorBot() {}

int JugadorBot::getNumero() const {
    return numero_;
}

bool JugadorBot::setNumero(int numero) {
    if (numero < 1) {
        return false;
    }
    numero_ = numero;
    setIdentificador("BOT" + to_string(numero));
    setNombre("Bot " + to_string(numero));
    return true;
}

char JugadorBot::getTipoSerializado() const {
    return 'B';
}

Perfil* JugadorBot::getPerfil() const {
    return nullptr;
}

bool JugadorBot::admiteJuego(TipoJuego juego) const {
    return juego == TipoJuego::DOMINO;
}

void JugadorBot::confirmarInicioTurno(Consola& /*consola*/) {}

void JugadorBot::mostrarManoPrivada(Consola& /*consola*/, const string& /*texto*/) {}

void JugadorBot::mostrarMensajePrivado(Consola& /*consola*/, const string& /*texto*/) {}

ComandoTurno JugadorBot::elegirComandoPrevio(Consola& /*consola*/) {
    return ComandoTurno::ACTUAR;
}

// Heuristica deterministica. En esta entrega aun no existen ManoDomino/CadenaDomino, por lo
// que solo se aplican los criterios 4 y 5 del diseno (extremo izquierdo primero y menor
// indice de ficha). Los criterios 1-3 (ganar, mayor suma, mayor movilidad) se agregan
// cuando se implemente Domino.
OpcionDomino JugadorBot::elegirJugadaDomino(const ContextoDomino& contexto, Consola& /*consola*/) {
    OpcionDomino mejor;
    if (contexto.opciones == nullptr || contexto.opciones->empty()) {
        return mejor;
    }
    const vector<OpcionDomino>& opciones = *contexto.opciones;
    mejor = opciones[0];
    for (size_t i = 1; i < opciones.size(); ++i) {
        const OpcionDomino& candidata = opciones[i];
        bool mejora = false;
        if (candidata.extremo != mejor.extremo) {
            mejora = (candidata.extremo == Extremo::IZQUIERDO);
        } else {
            mejora = (candidata.indiceFicha < mejor.indiceFicha);
        }
        if (mejora) {
            mejor = candidata;
        }
    }
    return mejor;
}

// Inalcanzable en la practica: Juego::agregarJugador rechaza al Bot en Scrabble.
// Por seguridad devuelve una accion siempre legal (pasar).
JugadaScrabble JugadorBot::elegirJugadaScrabble(const ContextoScrabble& /*contexto*/,
                                                Consola& /*consola*/) {
    JugadaScrabble jugada;
    jugada.pasar = true;
    return jugada;
}

void JugadorBot::finalizarTurno(Consola& /*consola*/) {}

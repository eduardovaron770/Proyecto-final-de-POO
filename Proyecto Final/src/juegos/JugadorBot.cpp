#include "JugadorBot.h"

#include "../domino/CadenaDomino.h"
#include "../domino/FichaDomino.h"
#include "../domino/ManoDomino.h"

using namespace std;

namespace {

// Clave de comparacion de una jugada: valores MAYORES son mejores, en orden lexicografico.
struct ClaveJugada {
    int gana;         // criterio 1: la jugada deja la mano vacia
    int suma;         // criterio 2: suma de la ficha jugada
    int movilidad;    // criterio 3: opciones jugables que quedan en la mano
    int izquierdo;    // criterio 4: preferir el extremo izquierdo
    long indiceNeg;   // criterio 5: menor indice de ficha (guardado en negativo)
};

bool esMejor(const ClaveJugada& a, const ClaveJugada& b) {
    if (a.gana != b.gana) {
        return a.gana > b.gana;
    }
    if (a.suma != b.suma) {
        return a.suma > b.suma;
    }
    if (a.movilidad != b.movilidad) {
        return a.movilidad > b.movilidad;
    }
    if (a.izquierdo != b.izquierdo) {
        return a.izquierdo > b.izquierdo;
    }
    return a.indiceNeg > b.indiceNeg;
}

// Cuenta las parejas (ficha, extremo) validas de la mano restante sobre la cadena resultante.
int contarOpcionesJugables(const ManoDomino& mano, size_t indiceExcluido,
                           const CadenaDomino& cadena) {
    int total = 0;
    for (size_t i = 0; i < mano.getTamano(); ++i) {
        if (i == indiceExcluido) {
            continue;
        }
        const FichaDomino& ficha = mano.getFicha(i);
        if (cadena.puedeColocar(ficha, Extremo::IZQUIERDO)) {
            ++total;
        }
        if (cadena.puedeColocar(ficha, Extremo::DERECHO)) {
            ++total;
        }
    }
    return total;
}

}  // namespace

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

// Heuristica determinista (criterios en orden de prioridad):
//   1. Jugada con la que gana (la mano queda vacia).
//   2. Ficha de mayor suma de puntos (a + b).
//   3. Jugada que deja mas opciones jugables (ficha, extremo) en la mano restante.
//   4. Preferir el extremo izquierdo.
//   5. Menor indice de ficha en la mano.
// Solo depende de la mano, la cadena y las opciones: no usa azar ni informacion oculta.
OpcionDomino JugadorBot::elegirJugadaDomino(const ContextoDomino& contexto, Consola& /*consola*/) {
    OpcionDomino mejor;
    if (contexto.opciones == nullptr || contexto.opciones->empty()) {
        return mejor;
    }
    const vector<OpcionDomino>& opciones = *contexto.opciones;
    const bool hayContexto = (contexto.mano != nullptr && contexto.cadena != nullptr);

    mejor = opciones[0];
    ClaveJugada claveMejor;
    bool primera = true;

    for (size_t i = 0; i < opciones.size(); ++i) {
        const OpcionDomino& opcion = opciones[i];
        ClaveJugada clave;
        clave.gana = 0;
        clave.suma = 0;
        clave.movilidad = 0;
        clave.izquierdo = (opcion.extremo == Extremo::IZQUIERDO) ? 1 : 0;
        clave.indiceNeg = -static_cast<long>(opcion.indiceFicha);

        if (hayContexto && opcion.indiceFicha < contexto.mano->getTamano()) {
            const FichaDomino& ficha = contexto.mano->getFicha(opcion.indiceFicha);
            clave.gana = (contexto.mano->getTamano() == 1) ? 1 : 0;
            clave.suma = ficha.getSuma();
            CadenaDomino resultante = *contexto.cadena;
            resultante.colocar(ficha, opcion.extremo);
            clave.movilidad = contarOpcionesJugables(*contexto.mano, opcion.indiceFicha, resultante);
        }

        if (primera || esMejor(clave, claveMejor)) {
            mejor = opcion;
            claveMejor = clave;
            primera = false;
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

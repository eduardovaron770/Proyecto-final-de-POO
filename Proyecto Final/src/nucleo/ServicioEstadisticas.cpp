#include "ServicioEstadisticas.h"

#include "../juegos/Jugador.h"
#include "Perfil.h"

using namespace std;

ServicioEstadisticas::ServicioEstadisticas() : totales_() {
    totales_[TipoJuego::DOMINO] = 0;
    totales_[TipoJuego::SCRABBLE] = 0;
}

void ServicioEstadisticas::registrarPartida(TipoJuego juego, const ResultadoPartida& resultado,
                                            const vector<Jugador*>& participantes) {
    for (size_t i = 0; i < resultado.jugadores.size(); ++i) {
        const ResultadoJugador& datos = resultado.jugadores[i];
        if (datos.asiento >= participantes.size() || participantes[datos.asiento] == nullptr) {
            continue;
        }
        Perfil* perfil = participantes[datos.asiento]->getPerfil();
        if (perfil != nullptr) {
            perfil->registrarResultado(juego, datos.veredicto);
        }
    }
    totales_[juego]++;
}

int ServicioEstadisticas::getTotalTerminadas(TipoJuego juego) const {
    map<TipoJuego, int>::const_iterator posicion = totales_.find(juego);
    if (posicion == totales_.end()) {
        return 0;
    }
    return posicion->second;
}

bool ServicioEstadisticas::setTotalTerminadas(TipoJuego juego, int total) {
    if (total < 0) {
        return false;
    }
    totales_[juego] = total;
    return true;
}

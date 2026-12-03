#include "ServicioEstadisticas.h"
#include "Consola.h"
#include <algorithm>

ServicioEstadisticas::ServicioEstadisticas()
    : totalPartidasTerminadasDomino(0), totalPartidasTerminadasScrabble(0) {}

void ServicioEstadisticas::limpiar() {
    registros.clear();
    totalPartidasTerminadasDomino = 0;
    totalPartidasTerminadasScrabble = 0;
}

void ServicioEstadisticas::setTotalesGlobales(int totalDomino, int totalScrabble) {
    totalPartidasTerminadasDomino = totalDomino >= 0 ? totalDomino : 0;
    totalPartidasTerminadasScrabble = totalScrabble >= 0 ? totalScrabble : 0;
}

int ServicioEstadisticas::getTotalPartidasTerminadasDomino() const {
    return totalPartidasTerminadasDomino;
}

int ServicioEstadisticas::getTotalPartidasTerminadasScrabble() const {
    return totalPartidasTerminadasScrabble;
}

int ServicioEstadisticas::buscarIndice(const std::string& alias) const {
    std::string buscado = Consola::aMayusculas(Consola::recortarEspacios(alias));
    for (size_t i = 0; i < registros.size(); ++i) {
        if (Consola::aMayusculas(registros[i].alias) == buscado) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void ServicioEstadisticas::asegurarJugador(const std::string& alias) {
    if (buscarIndice(alias) != -1) {
        return;
    }
    EstadisticaJugador nuevo;
    nuevo.alias = Consola::recortarEspacios(alias);
    registros.push_back(nuevo);
}

void ServicioEstadisticas::registrarResultadoPartida(const ResultadoPartida& resultado) {
    // Contar la partida terminada una sola vez a nivel global por juego
    if (resultado.tipoJuego == TipoJuego::DOMINO) {
        totalPartidasTerminadasDomino += 1;
    } else if (resultado.tipoJuego == TipoJuego::SCRABBLE) {
        totalPartidasTerminadasScrabble += 1;
    }

    for (size_t i = 0; i < resultado.resultados.size(); ++i) {
        const ResultadoJugador& r = resultado.resultados[i];
        if (r.tipo != TipoJugador::HUMANO) {
            continue;
        }

        asegurarJugador(r.alias);
        int idx = buscarIndice(r.alias);
        if (idx == -1) {
            continue;
        }

        EstadisticaJugador& est = registros[static_cast<size_t>(idx)];
        if (resultado.tipoJuego == TipoJuego::DOMINO) {
            est.partidasJugadasDomino += 1;
            est.puntosAcumuladosDomino += r.puntaje;
            if (r.ganador) {
                est.partidasGanadasDomino += 1;
            } else if (r.empatado) {
                est.partidasEmpatadasDomino += 1;
            } else {
                est.partidasPerdidasDomino += 1;
            }
        } else if (resultado.tipoJuego == TipoJuego::SCRABBLE) {
            est.partidasJugadasScrabble += 1;
            est.puntosAcumuladosScrabble += r.puntaje;
            if (r.ganador) {
                est.partidasGanadasScrabble += 1;
            } else if (r.empatado) {
                est.partidasEmpatadasScrabble += 1;
            } else {
                est.partidasPerdidasScrabble += 1;
            }
        }
    }
}

bool ServicioEstadisticas::agregarRegistroCargado(const EstadisticaJugador& est) {
    if (buscarIndice(est.alias) != -1) {
        return false;
    }
    registros.push_back(est);
    return true;
}

bool ServicioEstadisticas::eliminarJugador(const std::string& alias) {
    int idx = buscarIndice(alias);
    if (idx == -1) {
        return false;
    }
    registros.erase(registros.begin() + idx);
    return true;
}

const EstadisticaJugador* ServicioEstadisticas::obtenerPorAlias(const std::string& alias) const {
    int idx = buscarIndice(alias);
    if (idx == -1) {
        return nullptr;
    }
    return &registros[static_cast<size_t>(idx)];
}

std::vector<EstadisticaJugador> ServicioEstadisticas::obtenerRankingDomino() const {
    std::vector<EstadisticaJugador> copia = registros;
    std::sort(copia.begin(), copia.end(),
        [](const EstadisticaJugador& a, const EstadisticaJugador& b) {
            if (a.partidasGanadasDomino != b.partidasGanadasDomino) {
                return a.partidasGanadasDomino > b.partidasGanadasDomino;
            }
            if (a.partidasEmpatadasDomino != b.partidasEmpatadasDomino) {
                return a.partidasEmpatadasDomino > b.partidasEmpatadasDomino;
            }
            if (a.puntosAcumuladosDomino != b.puntosAcumuladosDomino) {
                return a.puntosAcumuladosDomino > b.puntosAcumuladosDomino;
            }
            return a.alias < b.alias;
        });
    return copia;
}

std::vector<EstadisticaJugador> ServicioEstadisticas::obtenerRankingScrabble() const {
    std::vector<EstadisticaJugador> copia = registros;
    std::sort(copia.begin(), copia.end(),
        [](const EstadisticaJugador& a, const EstadisticaJugador& b) {
            if (a.partidasGanadasScrabble != b.partidasGanadasScrabble) {
                return a.partidasGanadasScrabble > b.partidasGanadasScrabble;
            }
            if (a.partidasEmpatadasScrabble != b.partidasEmpatadasScrabble) {
                return a.partidasEmpatadasScrabble > b.partidasEmpatadasScrabble;
            }
            if (a.puntosAcumuladosScrabble != b.puntosAcumuladosScrabble) {
                return a.puntosAcumuladosScrabble > b.puntosAcumuladosScrabble;
            }
            return a.alias < b.alias;
        });
    return copia;
}

const std::vector<EstadisticaJugador>& ServicioEstadisticas::obtenerTodos() const {
    return registros;
}



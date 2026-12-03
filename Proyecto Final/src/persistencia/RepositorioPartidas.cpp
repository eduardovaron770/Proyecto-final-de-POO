#include "RepositorioPartidas.h"
#include "GestorArchivos.h"
#include "../nucleo/Consola.h"
#include "../nucleo/FabricaJuegos.h"
#include "../juegos/JugadorHumano.h"
#include "../juegos/JugadorBot.h"
#include <sstream>

RepositorioPartidas::RepositorioPartidas(const std::string& carpeta, int maxRanuras)
    : carpetaDatos(carpeta), maxRanuras(maxRanuras) {}

int RepositorioPartidas::getMaxRanuras() const {
    return maxRanuras;
}

bool RepositorioPartidas::esRanuraValida(int ranura) const {
    return ranura >= 1 && ranura <= maxRanuras;
}

std::string RepositorioPartidas::construirRutaRanura(int ranura) const {
    std::ostringstream oss;
    oss << carpetaDatos << "/partida_" << ranura << ".txt";
    return oss.str();
}

std::string RepositorioPartidas::tipoJuegoATexto(TipoJuego tipo) const {
    if (tipo == TipoJuego::DOMINO) {
        return "DOMINO";
    }
    if (tipo == TipoJuego::SCRABBLE) {
        return "SCRABBLE";
    }
    return "NINGUNO";
}

TipoJuego RepositorioPartidas::textoATipoJuego(const std::string& texto) const {
    std::string limpio = Consola::aMayusculas(Consola::recortarEspacios(texto));
    if (limpio == "DOMINO") {
        return TipoJuego::DOMINO;
    }
    if (limpio == "SCRABBLE") {
        return TipoJuego::SCRABBLE;
    }
    return TipoJuego::NINGUNO;
}

bool RepositorioPartidas::estaRanuraOcupada(int ranura) const {
    if (!esRanuraValida(ranura)) {
        return false;
    }
    std::string ruta = construirRutaRanura(ranura);
    return GestorArchivos::existeArchivo(ruta) ||
           GestorArchivos::existeArchivo(ruta + ".bak");
}

std::vector<InfoRanura> RepositorioPartidas::listarRanuras() const {
    std::vector<InfoRanura> lista;
    for (int r = 1; r <= maxRanuras; ++r) {
        InfoRanura info;
        info.ranura = r;
        info.ocupada = false;

        if (estaRanuraOcupada(r)) {
            std::vector<std::string> lineas;
            bool recuperado = false;
            std::string err;
            if (GestorArchivos::leerConRecuperacion(
                    construirRutaRanura(r), lineas, recuperado, err) &&
                lineas.size() >= 2) {
                std::vector<std::string> cab = Consola::dividir(lineas[0], '|');
                std::vector<std::string> jugCab = Consola::dividir(lineas[1], '|');
                int numJug = 0;

                if (cab.size() == 5 && cab[0] == "PARTIDA" &&
                    jugCab.size() == 2 && jugCab[0] == "JUGADORES" &&
                    Consola::esEnteroValido(jugCab[1], numJug) &&
                    numJug >= 2 && numJug <= 4 &&
                    lineas.size() >= static_cast<size_t>(2 + numJug)) {
                    info.ocupada = true;
                    info.nombrePartida = cab[1];
                    info.tipoJuego = textoATipoJuego(cab[2]);
                    info.fechaGuardado = cab[3];
                    info.turnoPendiente = cab[4];
                    info.numeroJugadores = numJug;

                    for (int j = 0; j < numJug; ++j) {
                        std::vector<std::string> pj = Consola::dividir(
                            lineas[static_cast<size_t>(2 + j)], '|'
                        );
                        if (pj.size() == 4) {
                            info.participantes.push_back(pj[2] + " (" + pj[1] + ")");
                        }
                    }
                }
            }
        }
        lista.push_back(info);
    }
    return lista;
}

bool RepositorioPartidas::guardarPartida(int ranura,
                                         const std::string& nombrePartida,
                                         const Juego& juego,
                                         const std::string& fechaGuardado) const {
    if (!esRanuraValida(ranura)) {
        return false;
    }

    const std::vector<Jugador*>& jugadores = juego.getJugadores();
    if (jugadores.size() < 2 || jugadores.size() > 4) {
        return false;
    }

    int idxTurno = juego.getIndiceTurnoActual();
    std::string aliasTurno = (idxTurno >= 0 && idxTurno < static_cast<int>(jugadores.size()))
                                 ? jugadores[static_cast<size_t>(idxTurno)]->getAlias()
                                 : "Desconocido";

    std::ostringstream oss;
    oss << "PARTIDA|" << nombrePartida << "|"
        << tipoJuegoATexto(juego.getTipoJuego()) << "|"
        << fechaGuardado << "|"
        << aliasTurno << "\n";
    oss << "JUGADORES|" << jugadores.size() << "\n";

    for (size_t i = 0; i < jugadores.size(); ++i) {
        std::string tipoStr = (jugadores[i]->getTipo() == TipoJugador::HUMANO) ? "HUMANO" : "BOT";
        oss << "JUGADOR|" << tipoStr << "|"
            << jugadores[i]->getAlias() << "|"
            << jugadores[i]->getPuntaje() << "\n";
    }

    oss << "ESTADO_JUEGO\n";
    oss << juego.serializar();

    return GestorArchivos::guardarConRespaldo(construirRutaRanura(ranura), oss.str());
}

Juego* RepositorioPartidas::cargarPartida(int ranura,
                                          const RegistroJugadores& registro,
                                          const Diccionario* diccionarioScrabble,
                                          std::string& nombrePartidaSalida,
                                          std::string& mensajeError) const {
    if (!esRanuraValida(ranura)) {
        mensajeError = "Numero de ranura fuera de rango.";
        return nullptr;
    }

    std::vector<std::string> lineas;
    bool recuperado = false;
    if (!GestorArchivos::leerConRecuperacion(
            construirRutaRanura(ranura), lineas, recuperado, mensajeError)) {
        return nullptr;
    }

    if (lineas.size() < 5) {
        mensajeError = "Archivo de partida demasiado corto o corrupto.";
        return nullptr;
    }

    std::vector<std::string> cab = Consola::dividir(lineas[0], '|');
    if (cab.size() != 5 || cab[0] != "PARTIDA") {
        mensajeError = "Cabecera de partida invalida.";
        return nullptr;
    }

    nombrePartidaSalida = Consola::recortarEspacios(cab[1]);
    TipoJuego tipo = textoATipoJuego(cab[2]);
    if (tipo == TipoJuego::NINGUNO || nombrePartidaSalida.empty()) {
        mensajeError = "Nombre o tipo de juego invalido en el archivo guardado.";
        return nullptr;
    }

    std::vector<std::string> jugCab = Consola::dividir(lineas[1], '|');
    int numJugadores = 0;
    if (jugCab.size() != 2 || jugCab[0] != "JUGADORES" ||
        !Consola::esEnteroValido(jugCab[1], numJugadores) ||
        numJugadores < 2 || numJugadores > 4) {
        mensajeError = "Cantidad de jugadores invalida en el archivo guardado.";
        return nullptr;
    }

    size_t idxSeparadorEstado = static_cast<size_t>(2 + numJugadores);
    if (lineas.size() <= idxSeparadorEstado ||
        Consola::recortarEspacios(lineas[idxSeparadorEstado]) != "ESTADO_JUEGO") {
        mensajeError = "No se encontro el bloque ESTADO_JUEGO.";
        return nullptr;
    }

    std::vector<Jugador*> participantes;
    std::vector<std::string> aliasUsados;

    auto liberarTemporales = [&]() {
        for (size_t i = 0; i < participantes.size(); ++i) {
            delete participantes[i];
        }
        participantes.clear();
    };

    for (int j = 0; j < numJugadores; ++j) {
        std::vector<std::string> pj = Consola::dividir(lineas[static_cast<size_t>(2 + j)], '|');
        if (pj.size() != 4 || pj[0] != "JUGADOR") {
            liberarTemporales();
            mensajeError = "Registro de jugador corrupto en partida guardada.";
            return nullptr;
        }

        std::string tipoStr = Consola::aMayusculas(Consola::recortarEspacios(pj[1]));
        std::string alias = Consola::recortarEspacios(pj[2]);
        int puntaje = 0;

        if (alias.empty() || !Consola::esEnteroValido(pj[3], puntaje)) {
            liberarTemporales();
            mensajeError = "Alias o puntaje invalido en jugador guardado.";
            return nullptr;
        }

        std::string aliasMayus = Consola::aMayusculas(alias);
        for (size_t a = 0; a < aliasUsados.size(); ++a) {
            if (aliasUsados[a] == aliasMayus) {
                liberarTemporales();
                mensajeError = "Alias duplicado en los participantes de la partida guardada.";
                return nullptr;
            }
        }
        aliasUsados.push_back(aliasMayus);

        if (tipoStr == "HUMANO") {
            const Perfil* perfil = registro.obtenerPerfil(alias);
            if (perfil == nullptr) {
                liberarTemporales();
                mensajeError = "El perfil humano '" + alias + "' no existe en el registro actual.";
                return nullptr;
            }
            JugadorHumano* humano = new JugadorHumano(perfil);
            humano->setPuntaje(puntaje);
            participantes.push_back(humano);
        } else if (tipoStr == "BOT") {
            JugadorBot* bot = new JugadorBot(alias);
            bot->setPuntaje(puntaje);
            participantes.push_back(bot);
        } else {
            liberarTemporales();
            mensajeError = "Tipo de jugador desconocido en partida guardada.";
            return nullptr;
        }
    }

    Juego* juego = FabricaJuegos::crearJuego(tipo, diccionarioScrabble);
    if (juego == nullptr) {
        liberarTemporales();
        mensajeError = "No se pudo instanciar el motor de juego.";
        return nullptr;
    }

    std::vector<std::string> lineasEstado;
    for (size_t i = idxSeparadorEstado + 1; i < lineas.size(); ++i) {
        if (!Consola::recortarEspacios(lineas[i]).empty()) {
            lineasEstado.push_back(lineas[i]);
        }
    }

    if (!juego->deserializar(lineasEstado, participantes, mensajeError)) {
        liberarTemporales();
        delete juego;
        return nullptr;
    }

    return juego;
}

bool RepositorioPartidas::eliminarRanura(int ranura) const {
    if (!esRanuraValida(ranura)) {
        return false;
    }
    return GestorArchivos::eliminarArchivoYRespaldo(construirRutaRanura(ranura));
}



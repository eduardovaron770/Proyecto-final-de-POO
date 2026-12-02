#include "RepositorioEstadisticas.h"

#include <set>
#include <vector>

#include "../nucleo/Perfil.h"
#include "../nucleo/RegistroJugadores.h"
#include "../nucleo/ServicioEstadisticas.h"
#include "../nucleo/Tipos.h"

using namespace std;

namespace {

const char* const ARCHIVO = "estadisticas.txt";
const char* const TIPO = "ESTADISTICAS";
const int VERSION = 1;
const size_t MAXIMO_DETALLES = 5;

const TipoJuego TODOS_LOS_JUEGOS[] = {TipoJuego::DOMINO, TipoJuego::SCRABBLE};
const size_t CANTIDAD_JUEGOS = sizeof(TODOS_LOS_JUEGOS) / sizeof(TODOS_LOS_JUEGOS[0]);

string nombreEnArchivo(TipoJuego juego) {
    return juego == TipoJuego::DOMINO ? "DOMINO" : "SCRABBLE";
}

bool juegoDesdeNombre(const string& nombre, TipoJuego& juego) {
    if (nombre == "DOMINO") {
        juego = TipoJuego::DOMINO;
        return true;
    }
    if (nombre == "SCRABBLE") {
        juego = TipoJuego::SCRABBLE;
        return true;
    }
    return false;
}

}  // namespace

RepositorioEstadisticas::RepositorioEstadisticas(GestorArchivos& archivos)
    : archivos_(archivos), protegido_(false) {}

bool RepositorioEstadisticas::isProtegido() const {
    return protegido_;
}

ContenidoArchivo::Estado RepositorioEstadisticas::cargar(RegistroJugadores& registro,
                                                         ServicioEstadisticas& servicio,
                                                         string& mensaje) {
    mensaje.clear();
    protegido_ = false;

    ContenidoArchivo contenido = archivos_.leerValidado(ARCHIVO, TIPO, VERSION);
    switch (contenido.estado) {
        case ContenidoArchivo::Estado::NO_EXISTE:
            return ContenidoArchivo::Estado::NO_EXISTE;
        case ContenidoArchivo::Estado::VACIO:
            mensaje = string("Aviso: ") + ARCHIVO +
                      " esta vacio. Las estadisticas inician en cero.";
            return ContenidoArchivo::Estado::VACIO;
        case ContenidoArchivo::Estado::CORRUPTO:
            mensaje = string("Aviso: ") + ARCHIVO + " no es valido (" + contenido.detalle +
                      "). Las estadisticas inician en cero. Cuando se guarden, el archivo "
                      "danado se conservara como copia (" + ARCHIVO + ".corrupto).";
            protegido_ = true;
            return ContenidoArchivo::Estado::CORRUPTO;
        case ContenidoArchivo::Estado::OK:
            break;
    }

    int lineasAplicadas = 0;
    int totalDescartes = 0;
    vector<string> descartes;
    set<string> totalesVistos;
    set<string> resumenesVistos;

    for (size_t i = 0; i < contenido.cuerpo.size(); ++i) {
        const string prefijo = "linea " + to_string(i + 2) + ": ";
        const vector<string> campos = GestorArchivos::dividir(contenido.cuerpo[i], '|');
        string problema;

        if (campos.size() == 3 && campos[0] == "G") {
            TipoJuego juego = TipoJuego::DOMINO;
            int total = 0;
            if (!juegoDesdeNombre(campos[1], juego)) {
                problema = "juego desconocido '" + campos[1] + "'";
            } else if (!GestorArchivos::aEntero(campos[2], total) || total < 0) {
                problema = "total invalido";
            } else if (!totalesVistos.insert(campos[1]).second) {
                problema = "total global repetido para " + campos[1];
            } else {
                servicio.setTotalTerminadas(juego, total);
            }
        } else if (campos.size() == 7 && campos[0] == "E") {
            const string id = RegistroJugadores::normalizarId(campos[1]);
            TipoJuego juego = TipoJuego::DOMINO;
            Perfil* perfil = registro.buscar(id);
            ResumenJuego resumen;
            if (perfil == nullptr) {
                problema = "el jugador " + id + " no esta registrado";
            } else if (!juegoDesdeNombre(campos[2], juego)) {
                problema = "juego desconocido '" + campos[2] + "'";
            } else if (!GestorArchivos::aEntero(campos[3], resumen.terminadas) ||
                       !GestorArchivos::aEntero(campos[4], resumen.victorias) ||
                       !GestorArchivos::aEntero(campos[5], resumen.empates) ||
                       !GestorArchivos::aEntero(campos[6], resumen.derrotas)) {
                problema = "valores numericos invalidos";
            } else if (!resumenesVistos.insert(id + "|" + campos[2]).second) {
                problema = "estadistica repetida para " + id + " en " + campos[2];
            } else if (!perfil->fijarResumen(juego, resumen)) {
                problema = "estadistica incoherente para " + id +
                           " (terminadas != victorias + empates + derrotas, o negativa)";
            }
        } else {
            problema = "formato desconocido";
        }

        if (problema.empty()) {
            ++lineasAplicadas;
        } else {
            ++totalDescartes;
            descartes.push_back(prefijo + problema);
        }
    }

    mensaje = "Estadisticas cargadas (" + to_string(lineasAplicadas) + " registros).";
    if (!contenido.detalle.empty()) {
        mensaje += " " + contenido.detalle;
    }
    if (totalDescartes > 0) {
        protegido_ = true;
        mensaje += "\nAviso: se descartaron " + to_string(totalDescartes) + " lineas de " +
                   ARCHIVO + ":";
        for (size_t i = 0; i < descartes.size() && i < MAXIMO_DETALLES; ++i) {
            mensaje += "\n  - " + descartes[i];
        }
        if (descartes.size() > MAXIMO_DETALLES) {
            mensaje += "\n  - ...";
        }
    }
    return ContenidoArchivo::Estado::OK;
}

bool RepositorioEstadisticas::guardar(const RegistroJugadores& registro,
                                      const ServicioEstadisticas& servicio, string& mensaje) {
    mensaje.clear();

    if (protegido_) {
        string copia;
        if (!archivos_.apartarArchivo(ARCHIVO, ".corrupto", copia)) {
            mensaje = string("No se pudo conservar una copia de ") + ARCHIVO +
                      " antes de reescribirlo; no se guardo nada para no perder datos.";
            return false;
        }
        if (!copia.empty()) {
            mensaje = "Se conservo el archivo original como " + copia + ".";
        }
    }

    vector<string> cuerpo;
    for (size_t j = 0; j < CANTIDAD_JUEGOS; ++j) {
        cuerpo.push_back("G|" + nombreEnArchivo(TODOS_LOS_JUEGOS[j]) + "|" +
                         to_string(servicio.getTotalTerminadas(TODOS_LOS_JUEGOS[j])));
    }
    const vector<Perfil*>& perfiles = registro.getPerfiles();
    for (size_t i = 0; i < perfiles.size(); ++i) {
        for (size_t j = 0; j < CANTIDAD_JUEGOS; ++j) {
            const ResumenJuego& resumen = perfiles[i]->getResumen(TODOS_LOS_JUEGOS[j]);
            if (resumen.terminadas == 0) {
                continue;   // sin partidas: no se escribe (al cargar queda en cero)
            }
            cuerpo.push_back("E|" + perfiles[i]->getId() + "|" +
                             nombreEnArchivo(TODOS_LOS_JUEGOS[j]) + "|" +
                             to_string(resumen.terminadas) + "|" + to_string(resumen.victorias) +
                             "|" + to_string(resumen.empates) + "|" +
                             to_string(resumen.derrotas));
        }
    }

    string error;
    if (!archivos_.escribirAtomico(ARCHIVO, TIPO, VERSION, cuerpo, error)) {
        mensaje = error;
        return false;
    }
    protegido_ = false;
    return true;
}

#include "RepositorioJugadores.h"

#include <vector>

#include "../nucleo/Perfil.h"
#include "../nucleo/RegistroJugadores.h"

using namespace std;

namespace {

const char* const ARCHIVO = "jugadores.txt";
const char* const TIPO = "JUGADORES";
const int VERSION = 1;
const size_t MAXIMO_DETALLES = 5;

}  // namespace

RepositorioJugadores::RepositorioJugadores(GestorArchivos& archivos)
    : archivos_(archivos), protegido_(false) {}

bool RepositorioJugadores::isProtegido() const {
    return protegido_;
}

ContenidoArchivo::Estado RepositorioJugadores::cargar(RegistroJugadores& registro,
                                                      string& mensaje) {
    mensaje.clear();
    protegido_ = false;

    ContenidoArchivo contenido = archivos_.leerValidado(ARCHIVO, TIPO, VERSION);
    switch (contenido.estado) {
        case ContenidoArchivo::Estado::NO_EXISTE:
            return ContenidoArchivo::Estado::NO_EXISTE;
        case ContenidoArchivo::Estado::VACIO:
            mensaje = string("Aviso: ") + ARCHIVO +
                      " esta vacio. Se inicia sin jugadores registrados.";
            return ContenidoArchivo::Estado::VACIO;
        case ContenidoArchivo::Estado::CORRUPTO:
            mensaje = string("Aviso: ") + ARCHIVO + " no es valido (" + contenido.detalle +
                      "). Se inicia sin jugadores. Si registra alguno, el archivo danado se "
                      "conservara como copia (" + ARCHIVO + ".corrupto).";
            protegido_ = true;
            return ContenidoArchivo::Estado::CORRUPTO;
        case ContenidoArchivo::Estado::OK:
            break;
    }

    int cargados = 0;
    int conteoDeclarado = -1;
    vector<string> descartes;
    int totalDescartes = 0;

    for (size_t i = 0; i < contenido.cuerpo.size(); ++i) {
        const string prefijo = "linea " + to_string(i + 2) + ": ";
        const vector<string> campos = GestorArchivos::dividir(contenido.cuerpo[i], '|');

        if (i == 0 && campos.size() == 2 && campos[0] == "N") {
            int declarado = 0;
            if (GestorArchivos::aEntero(campos[1], declarado) && declarado >= 0) {
                conteoDeclarado = declarado;
            } else {
                ++totalDescartes;
                descartes.push_back(prefijo + "conteo N invalido");
            }
            continue;
        }
        if (campos.size() != 2) {
            ++totalDescartes;
            descartes.push_back(prefijo + "formato invalido (se esperaba ID|nombre)");
            continue;
        }
        const string id = RegistroJugadores::normalizarId(campos[0]);
        if (!RegistroJugadores::idValido(id)) {
            ++totalDescartes;
            descartes.push_back(prefijo + "ID invalido '" + campos[0] + "'");
            continue;
        }
        if (!RegistroJugadores::nombreValido(campos[1])) {
            ++totalDescartes;
            descartes.push_back(prefijo + "nombre invalido para el ID " + id);
            continue;
        }
        string error;
        if (registro.registrar(id, campos[1], error) == nullptr) {
            ++totalDescartes;
            descartes.push_back(prefijo + error);
            continue;
        }
        ++cargados;
    }

    mensaje = "Jugadores cargados: " + to_string(cargados) + ".";
    if (!contenido.detalle.empty()) {
        mensaje += " " + contenido.detalle;
    }
    if (conteoDeclarado >= 0 && conteoDeclarado != cargados + totalDescartes) {
        mensaje += "\nAviso: el conteo declarado (" + to_string(conteoDeclarado) +
                   ") no coincide con las lineas leidas (" +
                   to_string(cargados + totalDescartes) + ").";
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

bool RepositorioJugadores::guardar(const RegistroJugadores& registro, string& mensaje) {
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

    const vector<Perfil*>& perfiles = registro.getPerfiles();
    vector<string> cuerpo;
    cuerpo.push_back("N|" + to_string(perfiles.size()));
    for (size_t i = 0; i < perfiles.size(); ++i) {
        cuerpo.push_back(perfiles[i]->getId() + "|" + perfiles[i]->getNombre());
    }

    string error;
    if (!archivos_.escribirAtomico(ARCHIVO, TIPO, VERSION, cuerpo, error)) {
        mensaje = error;
        return false;
    }
    protegido_ = false;
    return true;
}

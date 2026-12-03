#include "RepositorioJugadores.h"
#include "GestorArchivos.h"
#include "../nucleo/Consola.h"
#include <sstream>
#include <vector>

RepositorioJugadores::RepositorioJugadores(const std::string& ruta)
    : rutaArchivo(ruta) {}

bool RepositorioJugadores::guardar(const RegistroJugadores& registro) const {
    std::ostringstream oss;
    const std::vector<Perfil>& perfiles = registro.obtenerTodos();
    oss << "PERFILES|" << perfiles.size() << "\n";
    for (size_t i = 0; i < perfiles.size(); ++i) {
        oss << perfiles[i].serializar() << "\n";
    }
    return GestorArchivos::guardarConRespaldo(rutaArchivo, oss.str());
}

bool RepositorioJugadores::cargar(RegistroJugadores& registro,
                                  std::string& mensajeAdvertencia) const {
    registro.limpiar();
    mensajeAdvertencia.clear();

    if (!GestorArchivos::existeArchivo(rutaArchivo) &&
        !GestorArchivos::existeArchivo(rutaArchivo + ".bak")) {
        return true;
    }

    std::vector<std::string> lineas;
    bool recuperado = false;
    std::string errorLectura;

    if (!GestorArchivos::leerConRecuperacion(rutaArchivo, lineas, recuperado, errorLectura)) {
        mensajeAdvertencia = "No se pudo cargar el registro de jugadores: " + errorLectura;
        return false;
    }

    if (recuperado) {
        mensajeAdvertencia = "El archivo de jugadores estaba danado y fue restaurado desde su copia de respaldo.";
    }

    if (lineas.empty()) {
        return false;
    }

    std::vector<std::string> cabecera = Consola::dividir(lineas[0], '|');
    int cantidadEsperada = 0;
    if (cabecera.size() != 2 || cabecera[0] != "PERFILES" ||
        !Consola::esEnteroValido(cabecera[1], cantidadEsperada) || cantidadEsperada < 0) {
        mensajeAdvertencia = "Formato de cabecera invalido en archivo de jugadores.";
        return false;
    }

    int leidosValidos = 0;
    for (size_t i = 1; i < lineas.size(); ++i) {
        if (Consola::recortarEspacios(lineas[i]).empty()) {
            continue;
        }
        Perfil p;
        if (!Perfil::deserializar(lineas[i], p)) {
            mensajeAdvertencia = "Registro de perfil corrupto ignorado durante la carga.";
            continue;
        }
        if (registro.agregarPerfilCargado(p)) {
            leidosValidos += 1;
        }
    }

    if (leidosValidos != cantidadEsperada) {
        mensajeAdvertencia = "Advertencia: el numero de perfiles leidos no coincide con la cabecera.";
    }

    return true;
}



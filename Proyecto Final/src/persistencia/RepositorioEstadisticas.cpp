#include "RepositorioEstadisticas.h"
#include "GestorArchivos.h"
#include "../nucleo/Consola.h"
#include <sstream>
#include <vector>

RepositorioEstadisticas::RepositorioEstadisticas(const std::string& ruta)
    : rutaArchivo(ruta) {}

bool RepositorioEstadisticas::guardar(const ServicioEstadisticas& servicio) const {
    std::ostringstream oss;
    const std::vector<EstadisticaJugador>& lista = servicio.obtenerTodos();
    oss << "ESTADISTICAS|" << lista.size()
        << "|" << servicio.getTotalPartidasTerminadasDomino()
        << "|" << servicio.getTotalPartidasTerminadasScrabble() << "\n";

    for (size_t i = 0; i < lista.size(); ++i) {
        const EstadisticaJugador& e = lista[i];
        oss << e.alias << "|"
            << e.partidasJugadasDomino << "|"
            << e.partidasGanadasDomino << "|"
            << e.partidasEmpatadasDomino << "|"
            << e.partidasPerdidasDomino << "|"
            << e.puntosAcumuladosDomino << "|"
            << e.partidasJugadasScrabble << "|"
            << e.partidasGanadasScrabble << "|"
            << e.partidasEmpatadasScrabble << "|"
            << e.partidasPerdidasScrabble << "|"
            << e.puntosAcumuladosScrabble << "\n";
    }
    return GestorArchivos::guardarConRespaldo(rutaArchivo, oss.str());
}

bool RepositorioEstadisticas::cargar(ServicioEstadisticas& servicio,
                                     std::string& mensajeAdvertencia) const {
    mensajeAdvertencia.clear();

    if (!GestorArchivos::existeArchivo(rutaArchivo) &&
        !GestorArchivos::existeArchivo(rutaArchivo + ".bak")) {
        return true;
    }

    std::vector<std::string> lineas;
    bool recuperado = false;
    std::string errorLectura;

    if (!GestorArchivos::leerConRecuperacion(rutaArchivo, lineas, recuperado, errorLectura)) {
        mensajeAdvertencia = "No se pudieron cargar las estadisticas: " + errorLectura;
        return false;
    }

    if (recuperado) {
        mensajeAdvertencia = "Las estadisticas estaban danadas y se recuperaron desde respaldo.";
    }

    if (lineas.empty()) {
        return false;
    }

    std::vector<std::string> cabecera = Consola::dividir(lineas[0], '|');
    int cantidad = 0;
    int totalDomino = 0;
    int totalScrabble = 0;

    if (cabecera.size() != 4 || cabecera[0] != "ESTADISTICAS" ||
        !Consola::esEnteroValido(cabecera[1], cantidad) || cantidad < 0 ||
        !Consola::esEnteroValido(cabecera[2], totalDomino) || totalDomino < 0 ||
        !Consola::esEnteroValido(cabecera[3], totalScrabble) || totalScrabble < 0) {
        mensajeAdvertencia = "Cabecera invalida en archivo de estadisticas.";
        return false;
    }

    ServicioEstadisticas temporal;
    temporal.setTotalesGlobales(totalDomino, totalScrabble);

    int registrosValidos = 0;
    for (size_t i = 1; i < lineas.size(); ++i) {
        if (Consola::recortarEspacios(lineas[i]).empty()) {
            continue;
        }
        std::vector<std::string> p = Consola::dividir(lineas[i], '|');
        if (p.size() != 11) {
            mensajeAdvertencia = "Carga cancelada: registro de estadistica malformado en linea " + std::to_string(i + 1) + ".";
            return false;
        }

        EstadisticaJugador est;
        est.alias = Consola::recortarEspacios(p[0]);
        if (est.alias.empty()) {
            mensajeAdvertencia = "Carga cancelada: alias vacio en estadisticas.";
            return false;
        }

        if (!Consola::esEnteroValido(p[1], est.partidasJugadasDomino) ||
            !Consola::esEnteroValido(p[2], est.partidasGanadasDomino) ||
            !Consola::esEnteroValido(p[3], est.partidasEmpatadasDomino) ||
            !Consola::esEnteroValido(p[4], est.partidasPerdidasDomino) ||
            !Consola::esEnteroValido(p[5], est.puntosAcumuladosDomino) ||
            !Consola::esEnteroValido(p[6], est.partidasJugadasScrabble) ||
            !Consola::esEnteroValido(p[7], est.partidasGanadasScrabble) ||
            !Consola::esEnteroValido(p[8], est.partidasEmpatadasScrabble) ||
            !Consola::esEnteroValido(p[9], est.partidasPerdidasScrabble) ||
            !Consola::esEnteroValido(p[10], est.puntosAcumuladosScrabble)) {
            mensajeAdvertencia = "Carga cancelada: valor numerico invalido en estadisticas linea " + std::to_string(i + 1) + ".";
            return false;
        }

        if (est.partidasJugadasDomino < 0 || est.partidasGanadasDomino < 0 ||
            est.partidasEmpatadasDomino < 0 || est.partidasPerdidasDomino < 0 ||
            est.partidasJugadasScrabble < 0 || est.partidasGanadasScrabble < 0 ||
            est.partidasEmpatadasScrabble < 0 || est.partidasPerdidasScrabble < 0 ||
            est.partidasGanadasDomino + est.partidasEmpatadasDomino + est.partidasPerdidasDomino != est.partidasJugadasDomino ||
            est.partidasGanadasScrabble + est.partidasEmpatadasScrabble + est.partidasPerdidasScrabble != est.partidasJugadasScrabble) {
            mensajeAdvertencia = "Carga cancelada: estadistica negativa o inconsistente en linea " + std::to_string(i + 1) + ".";
            return false;
        }

        if (!temporal.agregarRegistroCargado(est)) {
            mensajeAdvertencia = "Carga cancelada: alias duplicado en estadisticas.";
            return false;
        }
        registrosValidos += 1;
    }

    if (registrosValidos != cantidad) {
        mensajeAdvertencia = "Carga cancelada: el numero de registros no coincide con la cabecera.";
        return false;
    }
    servicio = temporal;
    return true;
}

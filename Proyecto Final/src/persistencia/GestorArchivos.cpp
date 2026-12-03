#include "GestorArchivos.h"
#include "../nucleo/Consola.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <cctype>

uint32_t GestorArchivos::calcularChecksum(const std::string& contenido) {
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < contenido.size(); ++i) {
        hash ^= static_cast<unsigned char>(contenido[i]);
        hash *= 16777619u;
    }
    return hash;
}

std::string GestorArchivos::formatearHex(uint32_t valor) {
    std::ostringstream oss;
    oss << std::uppercase << std::hex << std::setfill('0') << std::setw(8) << valor;
    return oss.str();
}

bool GestorArchivos::parsearHex(const std::string& texto, uint32_t& salida) {
    std::string limpio = Consola::recortarEspacios(texto);
    if (limpio.size() != 8) {
        return false;
    }
    for (size_t i = 0; i < limpio.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(limpio[i]);
        if (!std::isxdigit(c)) {
            return false;
        }
    }
    std::istringstream iss(limpio);
    iss >> std::hex >> salida;
    return !iss.fail();
}

bool GestorArchivos::existeArchivo(const std::string& ruta) {
    std::ifstream f(ruta.c_str());
    return f.good();
}

bool GestorArchivos::guardarConRespaldo(const std::string& rutaFinal,
                                        const std::string& cuerpoDatos) {
    std::string normalizado = cuerpoDatos;
    if (!normalizado.empty() && normalizado.back() != '\n') {
        normalizado.push_back('\n');
    }

    uint32_t checksum = calcularChecksum(normalizado);
    std::string rutaTmp = rutaFinal + ".tmp";
    std::string rutaBak = rutaFinal + ".bak";

    std::ofstream out(rutaTmp.c_str(), std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << normalizado;
    out << "CHECKSUM|" << formatearHex(checksum) << "\n";
    out.flush();
    if (!out.good()) {
        out.close();
        std::remove(rutaTmp.c_str());
        return false;
    }
    out.close();

    if (existeArchivo(rutaFinal)) {
        std::remove(rutaBak.c_str());
        if (std::rename(rutaFinal.c_str(), rutaBak.c_str()) != 0) {
            std::remove(rutaTmp.c_str());
            return false;
        }
    }

    if (std::rename(rutaTmp.c_str(), rutaFinal.c_str()) != 0) {
        if (existeArchivo(rutaBak)) {
            std::rename(rutaBak.c_str(), rutaFinal.c_str());
        }
        std::remove(rutaTmp.c_str());
        return false;
    }

    return true;
}

bool GestorArchivos::leerYValidarUnArchivo(const std::string& ruta,
                                           std::vector<std::string>& lineasDatos) {
    std::ifstream in(ruta.c_str(), std::ios::binary);
    if (!in.is_open()) {
        return false;
    }

    std::vector<std::string> todasLasLineas;
    std::string linea;
    while (std::getline(in, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        todasLasLineas.push_back(linea);
    }
    in.close();

    if (todasLasLineas.empty()) {
        return false;
    }

    const std::string& ultima = todasLasLineas.back();
    std::vector<std::string> partesChecksum = Consola::dividir(ultima, '|');
    if (partesChecksum.size() != 2 || partesChecksum[0] != "CHECKSUM") {
        return false;
    }

    uint32_t checksumEsperado = 0;
    if (!parsearHex(partesChecksum[1], checksumEsperado)) {
        return false;
    }

    std::ostringstream cuerpoReconstruido;
    lineasDatos.clear();
    for (size_t i = 0; i + 1 < todasLasLineas.size(); ++i) {
        cuerpoReconstruido << todasLasLineas[i] << "\n";
        lineasDatos.push_back(todasLasLineas[i]);
    }

    uint32_t checksumReal = calcularChecksum(cuerpoReconstruido.str());
    return checksumReal == checksumEsperado;
}

bool GestorArchivos::leerConRecuperacion(const std::string& rutaFinal,
                                         std::vector<std::string>& lineasDatos,
                                         bool& recuperadoDesdeBackup,
                                         std::string& mensajeError) {
    recuperadoDesdeBackup = false;
    std::string rutaBak = rutaFinal + ".bak";

    if (existeArchivo(rutaFinal)) {
        if (leerYValidarUnArchivo(rutaFinal, lineasDatos)) {
            return true;
        }
    }

    if (existeArchivo(rutaBak)) {
        if (leerYValidarUnArchivo(rutaBak, lineasDatos)) {
            recuperadoDesdeBackup = true;
            // Restaurar el archivo principal sin tocar el respaldo validado.
            // guardarConRespaldo() reemplazaria .bak por el archivo principal
            // corrupto, destruyendo precisamente la copia que acaba de salvarnos.
            std::ostringstream oss;
            for (size_t i = 0; i < lineasDatos.size(); ++i) {
                oss << lineasDatos[i] << "\n";
            }
            std::string cuerpo = oss.str();
            if (!cuerpo.empty() && cuerpo.back() != '\n') cuerpo.push_back('\n');
            const std::string rutaTmp = rutaFinal + ".restore.tmp";
            std::ofstream out(rutaTmp.c_str(), std::ios::binary | std::ios::trunc);
            if (!out.is_open()) {
                mensajeError = "Se encontro un respaldo valido, pero no se pudo crear el archivo temporal de restauracion.";
                return false;
            }
            out << cuerpo;
            out << "CHECKSUM|" << formatearHex(calcularChecksum(cuerpo)) << "\n";
            out.flush();
            if (!out.good()) {
                out.close();
                std::remove(rutaTmp.c_str());
                mensajeError = "No se pudo escribir el archivo temporal de restauracion.";
                return false;
            }
            out.close();
            if (std::remove(rutaFinal.c_str()) != 0 && existeArchivo(rutaFinal)) {
                std::remove(rutaTmp.c_str());
                mensajeError = "No se pudo reemplazar el archivo principal corrupto.";
                return false;
            }
            if (std::rename(rutaTmp.c_str(), rutaFinal.c_str()) != 0) {
                std::remove(rutaTmp.c_str());
                mensajeError = "No se pudo restaurar el archivo principal desde el respaldo.";
                return false;
            }
            return true;
        }
    }

    if (!existeArchivo(rutaFinal) && !existeArchivo(rutaBak)) {
        mensajeError = "Archivo no encontrado.";
    } else {
        mensajeError = "Archivo principal y respaldo corruptos (checksum invalido).";
    }
    return false;
}

bool GestorArchivos::eliminarArchivoYRespaldo(const std::string& rutaFinal) {
    std::string rutaBak = rutaFinal + ".bak";
    std::string rutaTmp = rutaFinal + ".tmp";

    bool ok1 = !existeArchivo(rutaFinal) || (std::remove(rutaFinal.c_str()) == 0);
    bool ok2 = !existeArchivo(rutaBak) || (std::remove(rutaBak.c_str()) == 0);
    if (existeArchivo(rutaTmp)) {
        std::remove(rutaTmp.c_str());
    }
    return ok1 && ok2;
}

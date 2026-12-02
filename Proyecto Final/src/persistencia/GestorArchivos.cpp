#include "GestorArchivos.h"

#include <cstdio>
#include <fstream>

using namespace std;

namespace {

bool soloEspacios(const string& texto) {
    for (size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] != ' ' && texto[i] != '\t' && texto[i] != '\r' && texto[i] != '\n') {
            return false;
        }
    }
    return true;
}

bool empiezaCon(const string& texto, const string& prefijo) {
    return texto.size() >= prefijo.size() && texto.compare(0, prefijo.size(), prefijo) == 0;
}

string encabezado(const string& tipo, int version) {
    return "#CJM|" + tipo + "|v" + to_string(version);
}

bool archivoSePuedeAbrir(const string& ruta) {
    ifstream archivo(ruta.c_str());
    return archivo.good();
}

}  // namespace

GestorArchivos::GestorArchivos(const string& carpeta) : carpeta_(carpeta) {
    if (carpeta_.empty()) {
        carpeta_ = "datos";
    }
}

const string& GestorArchivos::getCarpeta() const {
    return carpeta_;
}

bool GestorArchivos::setCarpeta(const string& carpeta) {
    if (carpeta.empty()) {
        return false;
    }
    carpeta_ = carpeta;
    return true;
}

string GestorArchivos::getRuta(const string& nombre) const {
    char ultimo = carpeta_[carpeta_.size() - 1];
    if (ultimo == '/' || ultimo == '\\') {
        return carpeta_ + nombre;
    }
    return carpeta_ + "/" + nombre;
}

bool GestorArchivos::existe(const string& nombre) const {
    return archivoSePuedeAbrir(getRuta(nombre));
}

bool GestorArchivos::apartarArchivo(const string& nombre, const string& sufijo,
                                    string& destino) const {
    destino.clear();
    if (!existe(nombre)) {
        return true;
    }
    string candidato = nombre + sufijo;
    int intento = 1;
    while (existe(candidato) && intento < 100) {
        candidato = nombre + sufijo + to_string(intento);
        ++intento;
    }
    if (existe(candidato)) {
        return false;
    }
    if (std::rename(getRuta(nombre).c_str(), getRuta(candidato).c_str()) != 0) {
        return false;
    }
    destino = candidato;
    return true;
}

vector<string> GestorArchivos::dividir(const string& texto, char separador) {
    vector<string> partes;
    string actual;
    for (size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] == separador) {
            partes.push_back(actual);
            actual.clear();
        } else {
            actual += texto[i];
        }
    }
    partes.push_back(actual);
    return partes;
}

bool GestorArchivos::aEntero(const string& texto, int& valor) {
    if (texto.empty()) {
        return false;
    }
    size_t posicion = 0;
    bool negativo = false;
    if (texto[0] == '-') {
        negativo = true;
        posicion = 1;
    }
    if (posicion >= texto.size() || texto.size() - posicion > 9) {
        return false;
    }
    int acumulado = 0;
    for (; posicion < texto.size(); ++posicion) {
        if (texto[posicion] < '0' || texto[posicion] > '9') {
            return false;
        }
        acumulado = acumulado * 10 + (texto[posicion] - '0');
    }
    valor = negativo ? -acumulado : acumulado;
    return true;
}

uint32_t GestorArchivos::checksum(const string& datos) {
    uint32_t valor = 0x811C9DC5u;
    for (size_t i = 0; i < datos.size(); ++i) {
        valor ^= static_cast<uint32_t>(static_cast<unsigned char>(datos[i]));
        valor *= 0x01000193u;
    }
    return valor;
}

string GestorArchivos::aHexadecimal(uint32_t valor) {
    const char* digitos = "0123456789abcdef";
    string resultado(8, '0');
    for (int i = 7; i >= 0; --i) {
        resultado[static_cast<size_t>(i)] = digitos[valor & 0xFu];
        valor >>= 4;
    }
    return resultado;
}

ContenidoArchivo GestorArchivos::leerRuta(const string& ruta, const string& tipo,
                                          int version) const {
    ContenidoArchivo resultado;
    ifstream entrada(ruta.c_str());
    if (!entrada.good()) {
        resultado.estado = ContenidoArchivo::Estado::NO_EXISTE;
        return resultado;
    }

    vector<string> lineas;
    string linea;
    while (getline(entrada, linea)) {
        if (!linea.empty() && linea[linea.size() - 1] == '\r') {
            linea.erase(linea.size() - 1);
        }
        lineas.push_back(linea);
    }

    bool todoVacio = true;
    for (size_t i = 0; i < lineas.size(); ++i) {
        if (!soloEspacios(lineas[i])) {
            todoVacio = false;
            break;
        }
    }
    if (lineas.empty() || todoVacio) {
        resultado.estado = ContenidoArchivo::Estado::VACIO;
        return resultado;
    }

    resultado.estado = ContenidoArchivo::Estado::CORRUPTO;
    const string esperado = encabezado(tipo, version);
    if (lineas[0] != esperado) {
        resultado.detalle = "linea 1: encabezado invalido (se esperaba '" + esperado + "').";
        return resultado;
    }
    if (lineas.size() < 2) {
        resultado.detalle = "falta la linea final #FIN.";
        return resultado;
    }
    const string& pie = lineas[lineas.size() - 1];
    if (!empiezaCon(pie, "#FIN|") || pie.size() != 5 + 8) {
        resultado.detalle = "linea " + to_string(lineas.size()) + ": pie #FIN invalido o ausente.";
        return resultado;
    }

    string datos;
    for (size_t i = 0; i + 1 < lineas.size(); ++i) {
        datos += lineas[i];
        datos += '\n';
    }
    const string calculado = aHexadecimal(checksum(datos));
    if (pie.substr(5) != calculado) {
        resultado.detalle = "checksum distinto (esperado " + calculado + ", leido " +
                            pie.substr(5) + "): el archivo fue alterado o esta incompleto.";
        return resultado;
    }

    for (size_t i = 1; i + 1 < lineas.size(); ++i) {
        resultado.cuerpo.push_back(lineas[i]);
    }
    resultado.estado = ContenidoArchivo::Estado::OK;
    return resultado;
}

ContenidoArchivo GestorArchivos::leerValidado(const string& nombre, const string& tipo,
                                              int version) const {
    const string ruta = getRuta(nombre);
    if (archivoSePuedeAbrir(ruta)) {
        return leerRuta(ruta, tipo, version);
    }
    // Un corte entre los dos renombrados de escribirAtomico puede dejar solo la copia .bak.
    const string respaldo = ruta + ".bak";
    if (archivoSePuedeAbrir(respaldo)) {
        ContenidoArchivo recuperado = leerRuta(respaldo, tipo, version);
        if (recuperado.estado == ContenidoArchivo::Estado::OK) {
            recuperado.detalle = "Datos recuperados desde la copia " + respaldo + ".";
        }
        return recuperado;
    }
    ContenidoArchivo inexistente;
    inexistente.estado = ContenidoArchivo::Estado::NO_EXISTE;
    return inexistente;
}

bool GestorArchivos::escribirAtomico(const string& nombre, const string& tipo, int version,
                                     const vector<string>& cuerpo, string& error) const {
    for (size_t i = 0; i < cuerpo.size(); ++i) {
        if (empiezaCon(cuerpo[i], "#FIN|") || empiezaCon(cuerpo[i], "#CJM|") ||
            cuerpo[i].find('\n') != string::npos || cuerpo[i].find('\r') != string::npos) {
            error = "Linea de contenido invalida para el formato de archivo.";
            return false;
        }
    }

    const string ruta = getRuta(nombre);
    const string temporal = ruta + ".tmp";
    const string respaldo = ruta + ".bak";

    string datos = encabezado(tipo, version) + "\n";
    for (size_t i = 0; i < cuerpo.size(); ++i) {
        datos += cuerpo[i];
        datos += '\n';
    }
    const string pie = "#FIN|" + aHexadecimal(checksum(datos)) + "\n";

    {
        ofstream salida(temporal.c_str(), ios::out | ios::trunc);
        if (!salida.good()) {
            error = "No se pudo crear " + temporal + ". Verifique que exista la carpeta '" +
                    carpeta_ + "'.";
            return false;
        }
        salida << datos << pie;
        salida.flush();
        if (!salida.good()) {
            salida.close();
            std::remove(temporal.c_str());
            error = "Error de escritura en " + temporal + ".";
            return false;
        }
    }

    ContenidoArchivo verificacion = leerRuta(temporal, tipo, version);
    if (verificacion.estado != ContenidoArchivo::Estado::OK) {
        std::remove(temporal.c_str());
        error = "La verificacion del archivo temporal fallo; no se modifico " + ruta + ".";
        return false;
    }

    const bool existiaAntes = archivoSePuedeAbrir(ruta);
    if (existiaAntes) {
        std::remove(respaldo.c_str());
        if (std::rename(ruta.c_str(), respaldo.c_str()) != 0) {
            std::remove(temporal.c_str());
            error = "No se pudo preparar la copia de respaldo de " + ruta + ".";
            return false;
        }
    }
    if (std::rename(temporal.c_str(), ruta.c_str()) != 0) {
        if (existiaAntes) {
            std::rename(respaldo.c_str(), ruta.c_str());
        }
        std::remove(temporal.c_str());
        error = "No se pudo reemplazar " + ruta + "; se conservo la version anterior.";
        return false;
    }
    if (existiaAntes) {
        std::remove(respaldo.c_str());
    }
    return true;
}

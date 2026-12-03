#include "Perfil.h"
#include "Consola.h"

Perfil::Perfil() : alias(""), nombre(""), fechaRegistro("") {}

Perfil::Perfil(const std::string& alias, const std::string& nombre, const std::string& fechaRegistro)
    : alias(alias), nombre(nombre), fechaRegistro(fechaRegistro) {}

const std::string& Perfil::getAlias() const {
    return alias;
}

const std::string& Perfil::getNombre() const {
    return nombre;
}

const std::string& Perfil::getFechaRegistro() const {
    return fechaRegistro;
}

void Perfil::setAlias(const std::string& nuevoAlias) {
    alias = nuevoAlias;
}

void Perfil::setNombre(const std::string& nuevoNombre) {
    nombre = nuevoNombre;
}

void Perfil::setFechaRegistro(const std::string& nuevaFecha) {
    fechaRegistro = nuevaFecha;
}

std::string Perfil::serializar() const {
    return alias + "|" + nombre + "|" + fechaRegistro;
}

bool Perfil::deserializar(const std::string& linea, Perfil& salida) {
    std::vector<std::string> partes = Consola::dividir(linea, '|');
    if (partes.size() == 3) {
        std::string aliasLeido = Consola::recortarEspacios(partes[0]);
        std::string nombreLeido = Consola::recortarEspacios(partes[1]);
        std::string fechaLeida = Consola::recortarEspacios(partes[2]);
        if (aliasLeido.empty() || nombreLeido.empty() || fechaLeida.empty()) {
            return false;
        }
        salida = Perfil(aliasLeido, nombreLeido, fechaLeida);
        return true;
    }
    // Compatibilidad retroactiva con archivos de 2 campos
    if (partes.size() == 2) {
        std::string aliasLeido = Consola::recortarEspacios(partes[0]);
        std::string fechaLeida = Consola::recortarEspacios(partes[1]);
        if (aliasLeido.empty() || fechaLeida.empty()) {
            return false;
        }
        salida = Perfil(aliasLeido, aliasLeido, fechaLeida);
        return true;
    }
    return false;
}



#include "RegistroJugadores.h"
#include "Consola.h"
#include <cctype>

RegistroJugadores::RegistroJugadores() {}

void RegistroJugadores::limpiar() {
    perfiles.clear();
}

int RegistroJugadores::buscarIndicePorAlias(const std::string& alias) const {
    std::string buscado = Consola::aMayusculas(Consola::recortarEspacios(alias));
    for (size_t i = 0; i < perfiles.size(); ++i) {
        if (Consola::aMayusculas(perfiles[i].getAlias()) == buscado) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool RegistroJugadores::existeAlias(const std::string& alias) const {
    return buscarIndicePorAlias(alias) != -1;
}

bool RegistroJugadores::registrarPerfil(const std::string& alias,
                                        const std::string& nombre,
                                        std::string& mensajeError) {
    std::string limpioAlias = Consola::recortarEspacios(alias);
    if (limpioAlias.size() < 2 || limpioAlias.size() > 16) {
        mensajeError = "El identificador debe tener entre 2 y 16 caracteres.";
        return false;
    }

    for (size_t i = 0; i < limpioAlias.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(limpioAlias[i]);
        if (!std::isalnum(c) && limpioAlias[i] != '_') {
            mensajeError = "El identificador solo puede contener letras, numeros y guion bajo (_).";
            return false;
        }
    }

    std::string limpioNombre = Consola::recortarEspacios(nombre);
    if (limpioNombre.size() < 2 || limpioNombre.size() > 40) {
        mensajeError = "El nombre debe tener entre 2 y 40 caracteres.";
        return false;
    }

    if (limpioNombre.find('|') != std::string::npos) {
        mensajeError = "El nombre no puede contener el caracter '|'.";
        return false;
    }

    if (existeAlias(limpioAlias)) {
        mensajeError = "Ya existe un jugador registrado con ese identificador.";
        return false;
    }

    Perfil nuevo(limpioAlias, limpioNombre, Consola::obtenerFechaHoraActual());
    perfiles.push_back(nuevo);
    return true;
}

bool RegistroJugadores::agregarPerfilCargado(const Perfil& perfil) {
    if (existeAlias(perfil.getAlias())) {
        return false;
    }
    perfiles.push_back(perfil);
    return true;
}

bool RegistroJugadores::eliminarPerfil(const std::string& alias) {
    int indice = buscarIndicePorAlias(alias);
    if (indice == -1) {
        return false;
    }
    perfiles.erase(perfiles.begin() + indice);
    return true;
}

const Perfil* RegistroJugadores::obtenerPerfil(const std::string& alias) const {
    int indice = buscarIndicePorAlias(alias);
    if (indice == -1) {
        return nullptr;
    }
    return &perfiles[static_cast<size_t>(indice)];
}

const std::vector<Perfil>& RegistroJugadores::obtenerTodos() const {
    return perfiles;
}

int RegistroJugadores::cantidadPerfiles() const {
    return static_cast<int>(perfiles.size());
}



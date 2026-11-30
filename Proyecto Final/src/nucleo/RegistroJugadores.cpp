#include "RegistroJugadores.h"

#include "Perfil.h"

using namespace std;

namespace {

string recortarTexto(const string& texto) {
    size_t inicio = 0;
    size_t fin = texto.size();
    while (inicio < fin && (texto[inicio] == ' ' || texto[inicio] == '\t')) {
        ++inicio;
    }
    while (fin > inicio && (texto[fin - 1] == ' ' || texto[fin - 1] == '\t')) {
        --fin;
    }
    return texto.substr(inicio, fin - inicio);
}

}  // namespace

RegistroJugadores::RegistroJugadores() : perfiles_(), indice_() {}

RegistroJugadores::~RegistroJugadores() {
    vaciar();
}

string RegistroJugadores::normalizarId(const string& id) {
    string resultado = recortarTexto(id);
    for (size_t i = 0; i < resultado.size(); ++i) {
        if (resultado[i] >= 'a' && resultado[i] <= 'z') {
            resultado[i] = static_cast<char>(resultado[i] - 'a' + 'A');
        }
    }
    return resultado;
}

bool RegistroJugadores::idValido(const string& idNormalizado) {
    if (idNormalizado.empty() || idNormalizado.size() > 15) {
        return false;
    }
    for (size_t i = 0; i < idNormalizado.size(); ++i) {
        char caracter = idNormalizado[i];
        bool permitido = (caracter >= 'A' && caracter <= 'Z') ||
                         (caracter >= '0' && caracter <= '9') ||
                         caracter == '_' || caracter == '-';
        if (!permitido) {
            return false;
        }
    }
    return true;
}

bool RegistroJugadores::nombreValido(const string& nombre) {
    if (nombre.empty() || nombre.size() > 30) {
        return false;
    }
    for (size_t i = 0; i < nombre.size(); ++i) {
        unsigned char caracter = static_cast<unsigned char>(nombre[i]);
        if (caracter < 32 || caracter == 127 || caracter == '|' || caracter == ',' ||
            caracter == ';') {
            return false;
        }
    }
    return true;
}

Perfil* RegistroJugadores::registrar(const string& id, const string& nombre, string& error) {
    string idNormalizado = normalizarId(id);
    string nombreLimpio = recortarTexto(nombre);

    if (!idValido(idNormalizado)) {
        error = "ID invalido: use de 1 a 15 caracteres entre letras, numeros, '_' o '-'.";
        return nullptr;
    }
    if (!nombreValido(nombreLimpio)) {
        error = "Nombre invalido: de 1 a 30 caracteres, sin los simbolos | , ;";
        return nullptr;
    }
    if (indice_.find(idNormalizado) != indice_.end()) {
        error = "Ya existe un jugador con el ID " + idNormalizado + ".";
        return nullptr;
    }

    Perfil* nuevo = new Perfil(idNormalizado, nombreLimpio);
    try {
        perfiles_.push_back(nuevo);
        indice_[idNormalizado] = nuevo;
    } catch (...) {
        if (!perfiles_.empty() && perfiles_.back() == nuevo) {
            perfiles_.pop_back();
        }
        delete nuevo;
        throw;
    }
    return nuevo;
}

Perfil* RegistroJugadores::buscar(const string& id) const {
    map<string, Perfil*>::const_iterator posicion = indice_.find(normalizarId(id));
    if (posicion == indice_.end()) {
        return nullptr;
    }
    return posicion->second;
}

const vector<Perfil*>& RegistroJugadores::getPerfiles() const {
    return perfiles_;
}

size_t RegistroJugadores::getCantidad() const {
    return perfiles_.size();
}

void RegistroJugadores::vaciar() {
    indice_.clear();
    for (size_t i = 0; i < perfiles_.size(); ++i) {
        delete perfiles_[i];
        perfiles_[i] = nullptr;
    }
    perfiles_.clear();
}

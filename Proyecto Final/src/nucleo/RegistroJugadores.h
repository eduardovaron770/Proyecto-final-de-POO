#ifndef REGISTRO_JUGADORES_H
#define REGISTRO_JUGADORES_H

#include <cstddef>
#include <map>
#include <string>
#include <vector>

class Perfil;

// Propietario de todos los Perfil (new en registrar(), delete en el destructor).
class RegistroJugadores {
public:
    RegistroJugadores();
    ~RegistroJugadores();
    RegistroJugadores(const RegistroJugadores&) = delete;
    RegistroJugadores& operator=(const RegistroJugadores&) = delete;

    // ID: 1..15 caracteres [A-Z0-9_-] (se normaliza a mayusculas).
    // Nombre: 1..30 caracteres, sin '|' ',' ';' ni caracteres de control.
    static std::string normalizarId(const std::string& id);
    static bool idValido(const std::string& idNormalizado);
    static bool nombreValido(const std::string& nombre);

    // Devuelve el nuevo Perfil (propiedad del registro) o nullptr y el motivo en "error".
    Perfil* registrar(const std::string& id, const std::string& nombre, std::string& error);

    Perfil* buscar(const std::string& id) const;
    const std::vector<Perfil*>& getPerfiles() const;
    std::size_t getCantidad() const;

    // Libera todos los perfiles (uso en recargas controladas).
    void vaciar();

private:
    std::vector<Perfil*> perfiles_;          // PROPIETARIO
    std::map<std::string, Perfil*> indice_;  // indice NO propietario
};

#endif

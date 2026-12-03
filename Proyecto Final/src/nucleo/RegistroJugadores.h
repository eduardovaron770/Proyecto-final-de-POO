#ifndef REGISTRO_JUGADORES_H
#define REGISTRO_JUGADORES_H

#include "Perfil.h"
#include <vector>
#include <string>

class RegistroJugadores {
private:
    std::vector<Perfil> perfiles;

    int buscarIndicePorAlias(const std::string& alias) const;

public:
    RegistroJugadores();

    void limpiar();
    bool existeAlias(const std::string& alias) const;
    bool registrarPerfil(const std::string& alias, const std::string& nombre, std::string& mensajeError);
    bool agregarPerfilCargado(const Perfil& perfil);
    bool eliminarPerfil(const std::string& alias);
    const Perfil* obtenerPerfil(const std::string& alias) const;
    const std::vector<Perfil>& obtenerTodos() const;
    int cantidadPerfiles() const;
};

#endif // REGISTRO_JUGADORES_H



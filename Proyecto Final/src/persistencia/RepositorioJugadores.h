#ifndef REPOSITORIO_JUGADORES_H
#define REPOSITORIO_JUGADORES_H

#include "../nucleo/RegistroJugadores.h"
#include <string>

class RepositorioJugadores {
private:
    std::string rutaArchivo;

public:
    explicit RepositorioJugadores(const std::string& ruta);

    bool guardar(const RegistroJugadores& registro) const;
    bool cargar(RegistroJugadores& registro, std::string& mensajeAdvertencia) const;
};

#endif // REPOSITORIO_JUGADORES_H



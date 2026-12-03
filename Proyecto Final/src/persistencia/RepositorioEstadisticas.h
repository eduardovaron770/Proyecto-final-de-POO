#ifndef REPOSITORIO_ESTADISTICAS_H
#define REPOSITORIO_ESTADISTICAS_H

#include "../nucleo/ServicioEstadisticas.h"
#include <string>

class RepositorioEstadisticas {
private:
    std::string rutaArchivo;

public:
    explicit RepositorioEstadisticas(const std::string& ruta);

    bool guardar(const ServicioEstadisticas& servicio) const;
    bool cargar(ServicioEstadisticas& servicio, std::string& mensajeAdvertencia) const;
};

#endif // REPOSITORIO_ESTADISTICAS_H



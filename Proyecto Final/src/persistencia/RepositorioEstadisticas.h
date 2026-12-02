#ifndef REPOSITORIO_ESTADISTICAS_H
#define REPOSITORIO_ESTADISTICAS_H

#include <string>

#include "GestorArchivos.h"

class RegistroJugadores;
class ServicioEstadisticas;

// Lee y escribe datos/estadisticas.txt  (formato: #CJM|ESTADISTICAS|v1 ... #FIN|checksum).
//   G|<JUEGO>|<total de partidas terminadas>
//   E|<ID>|<JUEGO>|<terminadas>|<victorias>|<empates>|<derrotas>
// Se carga DESPUES de los jugadores: cada ID debe existir en el registro.
class RepositorioEstadisticas {
public:
    explicit RepositorioEstadisticas(GestorArchivos& archivos);   // asociacion NO propietaria

    ContenidoArchivo::Estado cargar(RegistroJugadores& registro, ServicioEstadisticas& servicio,
                                    std::string& mensaje);
    bool guardar(const RegistroJugadores& registro, const ServicioEstadisticas& servicio,
                 std::string& mensaje);
    bool isProtegido() const;

private:
    GestorArchivos& archivos_;
    bool protegido_;
};

#endif

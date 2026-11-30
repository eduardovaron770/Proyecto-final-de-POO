#ifndef SERVICIO_ESTADISTICAS_H
#define SERVICIO_ESTADISTICAS_H

#include <map>
#include <vector>

#include "Tipos.h"

class Jugador;

// Aplica el resultado de una partida terminada a los perfiles humanos y al total global.
class ServicioEstadisticas {
public:
    ServicioEstadisticas();

    // "participantes" debe estar en el mismo orden de asientos que "resultado.jugadores".
    // Los jugadores sin perfil (Bots) se omiten. Incrementa el total del juego UNA vez.
    void registrarPartida(TipoJuego juego, const ResultadoPartida& resultado,
                          const std::vector<Jugador*>& participantes);

    int getTotalTerminadas(TipoJuego juego) const;

    // Solo para cargar desde archivo. Rechaza valores negativos.
    bool setTotalTerminadas(TipoJuego juego, int total);

private:
    std::map<TipoJuego, int> totales_;
};

#endif

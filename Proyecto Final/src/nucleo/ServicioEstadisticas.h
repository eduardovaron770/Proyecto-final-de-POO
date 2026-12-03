#ifndef SERVICIO_ESTADISTICAS_H
#define SERVICIO_ESTADISTICAS_H

#include "Tipos.h"
#include <vector>
#include <string>

class ServicioEstadisticas {
private:
    std::vector<EstadisticaJugador> registros;
    int totalPartidasTerminadasDomino;
    int totalPartidasTerminadasScrabble;

    int buscarIndice(const std::string& alias) const;

public:
    ServicioEstadisticas();

    void limpiar();
    void asegurarJugador(const std::string& alias);
    void registrarResultadoPartida(const ResultadoPartida& resultado);
    bool agregarRegistroCargado(const EstadisticaJugador& est);
    bool eliminarJugador(const std::string& alias);

    void setTotalesGlobales(int totalDomino, int totalScrabble);
    int getTotalPartidasTerminadasDomino() const;
    int getTotalPartidasTerminadasScrabble() const;

    const EstadisticaJugador* obtenerPorAlias(const std::string& alias) const;
    std::vector<EstadisticaJugador> obtenerRankingDomino() const;
    std::vector<EstadisticaJugador> obtenerRankingScrabble() const;
    const std::vector<EstadisticaJugador>& obtenerTodos() const;
};

#endif // SERVICIO_ESTADISTICAS_H



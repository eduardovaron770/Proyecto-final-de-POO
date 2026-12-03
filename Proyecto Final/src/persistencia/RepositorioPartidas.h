#ifndef REPOSITORIO_PARTIDAS_H
#define REPOSITORIO_PARTIDAS_H

#include "../nucleo/Tipos.h"
#include "../nucleo/RegistroJugadores.h"
#include "../juegos/Juego.h"
#include "../scrabble/Diccionario.h"
#include <string>
#include <vector>

class RepositorioPartidas {
private:
    std::string carpetaDatos;
    int maxRanuras;

    std::string construirRutaRanura(int ranura) const;
    std::string tipoJuegoATexto(TipoJuego tipo) const;
    TipoJuego textoATipoJuego(const std::string& texto) const;

public:
    RepositorioPartidas(const std::string& carpeta = "datos", int maxRanuras = 3);

    int getMaxRanuras() const;
    bool esRanuraValida(int ranura) const;
    bool estaRanuraOcupada(int ranura) const;

    std::vector<InfoRanura> listarRanuras() const;
    bool guardarPartida(int ranura,
                        const std::string& nombrePartida,
                        const Juego& juego,
                        const std::string& fechaGuardado) const;
    Juego* cargarPartida(int ranura,
                         const RegistroJugadores& registro,
                         const Diccionario* diccionarioScrabble,
                         std::string& nombrePartidaSalida,
                         std::string& mensajeError) const;
    bool eliminarRanura(int ranura) const;
};

#endif // REPOSITORIO_PARTIDAS_H



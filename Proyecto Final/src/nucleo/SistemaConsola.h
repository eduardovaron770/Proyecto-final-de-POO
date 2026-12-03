#ifndef SISTEMA_CONSOLA_H
#define SISTEMA_CONSOLA_H

#include "Tipos.h"
#include "RegistroJugadores.h"
#include "ServicioEstadisticas.h"
#include "../scrabble/Diccionario.h"
#include "../persistencia/RepositorioJugadores.h"
#include "../persistencia/RepositorioEstadisticas.h"
#include "../persistencia/RepositorioPartidas.h"
#include "../juegos/Juego.h"
#include <vector>
#include <string>

class SistemaConsola {
private:
    RegistroJugadores registroJugadores;
    ServicioEstadisticas servicioEstadisticas;
    Diccionario diccionarioScrabble;

    RepositorioJugadores repoJugadores;
    RepositorioEstadisticas repoEstadisticas;
    RepositorioPartidas repoPartidas;

    Juego* partidaActual;
    int ranuraActiva;
    std::string nombrePartidaActiva;
    bool scrabbleDisponible;
    bool ejecutando;

    void inicializarSistema();
    void liberarPartidaActual();

    void mostrarMenuPrincipal();
    void mostrarInstrucciones() const;
    void gestionarPerfiles();
    void registrarNuevoPerfil();
    void listarPerfilesRegistrados() const;

    void iniciarNuevaPartida(TipoJuego tipo);
    std::vector<Jugador*> configurarParticipantes(TipoJuego tipo);
    const Perfil* seleccionarPerfilDisponible(const std::vector<std::string>& yaElegidos) const;
    void liberarParticipantes(std::vector<Jugador*>& participantes);

    void ejecutarBuclePartida();
    void guardarPartidaEnRanura();
    void cargarPartidaGuardada();
    void eliminarPartidaGuardada();
    void mostrarRanurasGuardadas() const;
    void mostrarEstadisticasYRankings() const;

public:
    SistemaConsola();
    ~SistemaConsola();

    void iniciar();
};

#endif // SISTEMA_CONSOLA_H



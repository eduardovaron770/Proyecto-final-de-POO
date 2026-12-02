#ifndef SISTEMA_CONSOLA_H
#define SISTEMA_CONSOLA_H

#include <string>

#include "../persistencia/GestorArchivos.h"
#include "../persistencia/RepositorioEstadisticas.h"
#include "../persistencia/RepositorioJugadores.h"
#include "../scrabble/Diccionario.h"
#include "Consola.h"
#include "FabricaJuegos.h"
#include "RegistroJugadores.h"
#include "ServicioEstadisticas.h"
#include "Tipos.h"

class Juego;

// Controlador: orquesta menus y el ciclo de vida de la partida activa mediante Juego*.
// No contiene reglas de juego.
class SistemaConsola {
public:
    SistemaConsola();
    ~SistemaConsola();   // libera juegoActivo_ ANTES de que se destruyan registro_ y diccionario_
    SistemaConsola(const SistemaConsola&) = delete;
    SistemaConsola& operator=(const SistemaConsola&) = delete;

    int ejecutar();      // bucle del menu principal; devuelve el codigo de salida

    int getIdRanuraActual() const;
    bool setIdRanuraActual(int idRanura);                        // >= 0 (0 = sin guardar)
    const std::string& getNombrePartidaActual() const;
    bool setNombrePartidaActual(const std::string& nombre);      // <= 40 caracteres, sin | , ;
    bool isPartidaActiva() const;

private:
    // Miembros por valor (composicion). El orden de declaracion es el orden de construccion:
    // fabrica_ usa diccionario_, que debe estar declarado antes.
    Consola consola_;
    GestorArchivos archivos_;
    RegistroJugadores registro_;
    ServicioEstadisticas estadisticas_;
    Diccionario diccionario_;
    RepositorioJugadores repoJugadores_;        // usa archivos_ (declarado antes)
    RepositorioEstadisticas repoEstadisticas_;  // usa archivos_ (declarado antes)
    FabricaJuegos fabrica_;

    // Partida activa (composicion 0..1). PROPIETARIO: SistemaConsola. Sin setter publico.
    Juego* juegoActivo_;
    int idRanuraActual_;
    std::string nombrePartidaActual_;
    bool resultadoRegistrado_;

    void cargarDatosGuardados();     // jugadores y luego estadisticas (en ese orden)
    void guardarJugadores();
    void guardarEstadisticas();
    void cargarDiccionario();
    void menuPrincipal();
    void registrarJugador();
    void listarJugadores();
    void mostrarEstadisticas();
    void menuNuevaPartida();
    bool seleccionarParticipantes(TipoJuego tipo);
    void jugarPartidaActiva();
    bool guardarPartidaActual();
    void finalizarPartida();
    void liberarJuegoActivo();
};

#endif

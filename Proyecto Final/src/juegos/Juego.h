#ifndef JUEGO_H
#define JUEGO_H

#include "../nucleo/Tipos.h"
#include "Jugador.h"
#include <vector>
#include <string>

class Juego {
protected:
    TipoJuego tipoJuego;
    EstadoPartida estado;
    std::vector<Jugador*> jugadores;
    int indiceTurnoActual;
    int numeroTurno;
    std::string motivoFinalizacion;

    void limpiarJugadores();
    void avanzarTurno();

public:
    explicit Juego(TipoJuego tipo);
    virtual ~Juego();

    TipoJuego getTipoJuego() const;
    EstadoPartida getEstado() const;
    int getIndiceTurnoActual() const;
    int getNumeroTurno() const;
    const std::vector<Jugador*>& getJugadores() const;

    void pausarPartida();
    void reanudarPartida();

    virtual bool iniciarNuevaPartida(const std::vector<Jugador*>& participantes) = 0;
    virtual void mostrarEstado() const = 0;
    virtual bool ejecutarTurno() = 0;
    virtual bool verificarFinPartida() = 0;
    virtual ResultadoPartida obtenerResultado() const = 0;

    virtual std::string serializar() const = 0;
    virtual bool deserializar(const std::vector<std::string>& lineas,
                              const std::vector<Jugador*>& participantes,
                              std::string& mensajeError) = 0;
};

#endif // JUEGO_H



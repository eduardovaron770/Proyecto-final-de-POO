#ifndef JUEGO_H
#define JUEGO_H

#include <cstddef>
#include <string>
#include <vector>

#include "../nucleo/Tipos.h"

class Consola;
class Jugador;

// Clase abstracta: contrato y esqueleto comun de una partida por turnos (2 a 4 jugadores).
// PROPIETARIO de los Jugador que recibe en agregarJugador (los libera en ~Juego).
class Juego {
public:
    static constexpr std::size_t MIN_JUGADORES = 2;
    static constexpr std::size_t MAX_JUGADORES = 4;

    virtual ~Juego();
    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;

    // Transferencia de propiedad: si devuelve true, Juego es dueno de "jugador".
    // Si devuelve false, el llamador conserva el puntero y debe hacer delete.
    bool agregarJugador(Jugador* jugador, std::string& error);

    const std::vector<Jugador*>& getJugadores() const;
    std::size_t getCantidadJugadores() const;
    Jugador* getJugadorActual() const;

    std::size_t getTurno() const;
    bool setTurno(std::size_t turno);                  // debe ser un asiento existente
    int getPasesConsecutivos() const;
    bool setPasesConsecutivos(int pases);              // 0..cantidad de jugadores
    bool isTerminada() const;
    void setTerminada(bool terminada);
    bool restaurarEstadoComun(std::size_t turno, int pases);   // uso al recuperar partidas

    // ---- plantilla del turno (no virtual) ----
    void presentarTurno(Consola& consola);             // confirmar -> estado publico -> mano privada
    ComandoTurno solicitarComando(Consola& consola);   // despacha en el Jugador actual

    // ---- contrato polimorfico ----
    virtual TipoJuego getTipo() const = 0;
    virtual std::string getNombre() const = 0;
    virtual std::string getInstrucciones() const = 0;
    virtual bool puedeIniciar(std::string& motivo) const;           // base: 2 a 4 jugadores
    // Disponibilidad previa, consultable ANTES de pedir participantes (base: siempre true).
    virtual bool isDisponible(std::string& motivo) const;
    virtual void iniciarPartida(Consola& consola) = 0;
    virtual ResultadoTurno ejecutarAccion(Consola& consola) = 0;
    virtual ResultadoPartida getResultado() const = 0;              // valido si isTerminada()
    virtual void mostrarEstadoPublico(Consola& consola) const = 0;
    virtual void mostrarResultadoFinal(Consola& consola) const = 0;
    virtual void serializar(std::vector<std::string>& lineas) const = 0;
    virtual bool deserializar(const std::vector<std::string>& lineas, std::string& error) = 0;

protected:
    Juego();
    virtual std::string describirManoActual() const = 0;
    void avanzarTurno();                               // (turno + 1) % cantidad de jugadores

private:
    std::vector<Jugador*> jugadores_;                  // PROPIETARIO
    std::size_t turno_;
    int pasesConsecutivos_;
    bool terminada_;
};

#endif

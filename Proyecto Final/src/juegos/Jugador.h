#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>

#include "../nucleo/Tipos.h"

class Consola;
class Perfil;

// Clase abstracta: un participante de una partida. Encapsula COMO se decide cada accion
// (persona o Bot) para que los juegos no necesiten saber quien juega.
class Jugador {
public:
    virtual ~Jugador();
    Jugador(const Jugador&) = delete;
    Jugador& operator=(const Jugador&) = delete;

    const std::string& getIdentificador() const;
    bool setIdentificador(const std::string& identificador);   // rechaza vacio
    const std::string& getNombre() const;
    bool setNombre(const std::string& nombre);                 // rechaza vacio

    // Clave unica en archivos: tipo + ':' + identificador (por ejemplo "H:ANA01").
    std::string getClave() const;

    // ---- contrato polimorfico ----
    virtual char getTipoSerializado() const = 0;               // 'H' o 'B'
    virtual Perfil* getPerfil() const = 0;                     // humano: su Perfil; Bot: nullptr
    virtual bool admiteJuego(TipoJuego juego) const = 0;

    virtual void confirmarInicioTurno(Consola& consola) = 0;
    virtual void mostrarManoPrivada(Consola& consola, const std::string& texto) = 0;
    virtual void mostrarMensajePrivado(Consola& consola, const std::string& texto) = 0;
    virtual ComandoTurno elegirComandoPrevio(Consola& consola) = 0;
    virtual OpcionDomino elegirJugadaDomino(const ContextoDomino& contexto, Consola& consola) = 0;
    virtual JugadaScrabble elegirJugadaScrabble(const ContextoScrabble& contexto,
                                                Consola& consola) = 0;
    virtual void finalizarTurno(Consola& consola) = 0;

protected:
    Jugador(const std::string& identificador, const std::string& nombre);

private:
    std::string identificador_;
    std::string nombre_;
};

#endif

#ifndef JUGADOR_BOT_H
#define JUGADOR_BOT_H

#include <string>

#include "Jugador.h"

// Oponente automatico (solo Domino). No tiene Perfil: no acumula estadisticas.
class JugadorBot : public Jugador {
public:
    explicit JugadorBot(int numero);   // identificador "BOT<n>", nombre "Bot <n>"
    ~JugadorBot() override;

    int getNumero() const;
    bool setNumero(int numero);        // rechaza numero < 1; actualiza identificador y nombre

    char getTipoSerializado() const override;
    Perfil* getPerfil() const override;                  // siempre nullptr
    bool admiteJuego(TipoJuego juego) const override;    // solo DOMINO

    void confirmarInicioTurno(Consola& consola) override;
    void mostrarManoPrivada(Consola& consola, const std::string& texto) override;
    void mostrarMensajePrivado(Consola& consola, const std::string& texto) override;
    ComandoTurno elegirComandoPrevio(Consola& consola) override;
    OpcionDomino elegirJugadaDomino(const ContextoDomino& contexto, Consola& consola) override;
    JugadaScrabble elegirJugadaScrabble(const ContextoScrabble& contexto,
                                        Consola& consola) override;
    void finalizarTurno(Consola& consola) override;

private:
    int numero_;
};

#endif

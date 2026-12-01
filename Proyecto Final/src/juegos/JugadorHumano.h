#ifndef JUGADOR_HUMANO_H
#define JUGADOR_HUMANO_H

#include <string>

#include "Jugador.h"

// Jugador controlado por una persona a traves de Consola.
class JugadorHumano : public Jugador {
public:
    // Precondicion: perfil != nullptr. El perfil NO se posee (agregacion): lo destruye
    // RegistroJugadores.
    explicit JugadorHumano(Perfil* perfil);
    ~JugadorHumano() override;

    char getTipoSerializado() const override;
    Perfil* getPerfil() const override;
    bool admiteJuego(TipoJuego juego) const override;

    void confirmarInicioTurno(Consola& consola) override;
    void mostrarManoPrivada(Consola& consola, const std::string& texto) override;
    void mostrarMensajePrivado(Consola& consola, const std::string& texto) override;
    ComandoTurno elegirComandoPrevio(Consola& consola) override;
    OpcionDomino elegirJugadaDomino(const ContextoDomino& contexto, Consola& consola) override;
    JugadaScrabble elegirJugadaScrabble(const ContextoScrabble& contexto,
                                        Consola& consola) override;
    void finalizarTurno(Consola& consola) override;

private:
    Perfil* perfil_;   // agregacion: referencia NO propietaria
};

#endif

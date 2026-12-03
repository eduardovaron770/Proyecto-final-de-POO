#ifndef DOMINO_H
#define DOMINO_H

#include "../juegos/Juego.h"
#include "CadenaDomino.h"
#include "ReservaDomino.h"
#include "ManoDomino.h"
#include <vector>
#include <string>

class Domino : public Juego {
private:
    CadenaDomino mesa;
    ReservaDomino reserva;
    std::vector<ManoDomino> manos;
    int pasesConsecutivos;
    int indiceGanadorRonda;
    std::vector<bool> jugadoresEmpatados;
    bool cierrePorBloqueo;
    FichaDomino fichaAperturaObligatoria;
    bool tieneFichaAperturaObligatoria;
    std::string ultimoEvento;

    void determinarJugadorInicial();
    bool verificarConjuntoCompleto28Fichas() const;
    void finalizarPartidaPorDomino(int indiceGanador);
    void finalizarPartidaPorBloqueo();
    bool aplicarJugada(int indiceJugador, size_t indiceFicha, char lado);

public:
    Domino();
    virtual ~Domino();

    virtual bool iniciarNuevaPartida(const std::vector<Jugador*>& participantes) override;
    virtual void mostrarEstado() const override;
    virtual bool ejecutarTurno() override;
    virtual bool verificarFinPartida() override;
    virtual ResultadoPartida obtenerResultado() const override;

    int procesarTurnoHumano(int indiceJugador);
    int procesarTurnoBot(int indiceJugador);

    virtual std::string serializar() const override;
    virtual bool deserializar(const std::vector<std::string>& lineas,
                              const std::vector<Jugador*>& participantes,
                              std::string& mensajeError) override;
};

#endif // DOMINO_H



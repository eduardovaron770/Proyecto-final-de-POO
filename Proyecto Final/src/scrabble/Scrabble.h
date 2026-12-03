#ifndef SCRABBLE_H
#define SCRABBLE_H

#include "../juegos/Juego.h"
#include "TableroScrabble.h"
#include "BolsaScrabble.h"
#include "ManoScrabble.h"
#include "Diccionario.h"
#include <vector>
#include <string>

class Scrabble : public Juego {
private:
    const Diccionario* diccionario;
    TableroScrabble tablero;
    BolsaScrabble bolsa;
    std::vector<ManoScrabble> manos;
    int pasesConsecutivos;
    int indiceGanador;
    std::vector<bool> jugadoresEmpatados;
    std::vector<int> puntosObtenidosPartida;
    std::vector<int> puntosDescontadosPartida;
    std::string ultimoEvento;

    void finalizarPartida(const std::string& motivo);
    bool intentarColocarPalabra(int indiceJugador, const JugadaScrabble& jugada, std::string& mensajeError);
    void generarJugadasBot(int indiceJugador, std::vector<JugadaScrabble>& candidatas) const;
    void mostrarJugadasValidas(int indiceJugador) const;

public:
    explicit Scrabble(const Diccionario* diccionarioCompartido);
    virtual ~Scrabble();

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

#endif // SCRABBLE_H

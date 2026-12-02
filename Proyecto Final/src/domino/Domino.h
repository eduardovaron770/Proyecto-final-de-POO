#ifndef DOMINO_H
#define DOMINO_H

#include <cstddef>
#include <string>
#include <vector>

#include "../juegos/Juego.h"
#include "CadenaDomino.h"
#include "ManoDomino.h"
#include "ReservaDomino.h"

// Domino doble seis con robo de fichas, 2 a 4 jugadores (humanos y/o Bots).
// Las decisiones las toma el Jugador (polimorfismo); Domino solo aplica y valida las reglas.
class Domino : public Juego {
public:
    static constexpr int FICHAS_INICIALES = 5;   // enunciado: cinco fichas por jugador
    static_assert(Juego::MAX_JUGADORES * FICHAS_INICIALES < 28,
                  "Las fichas repartidas deben ser menores que las 28 del doble-seis.");

    Domino();
    ~Domino() override;

    TipoJuego getTipo() const override;
    std::string getNombre() const override;
    std::string getInstrucciones() const override;
    void iniciarPartida(Consola& consola) override;
    ResultadoTurno ejecutarAccion(Consola& consola) override;
    ResultadoPartida getResultado() const override;
    void mostrarEstadoPublico(Consola& consola) const override;
    void mostrarResultadoFinal(Consola& consola) const override;

    // Carga util: TURNO, PASES, CADENA, MANO (una por asiento) y RESERVA.
    void serializar(std::vector<std::string>& lineas) const override;
    // Todo o nada: valida en estructuras temporales y solo al final reemplaza el estado.
    // Precondicion: los jugadores ya fueron agregados (en el orden guardado).
    bool deserializar(const std::vector<std::string>& lineas, std::string& error) override;

protected:
    std::string describirManoActual() const override;

private:
    CadenaDomino cadena_;                          // composicion
    ReservaDomino reserva_;                        // composicion
    std::vector<ManoDomino> manos_;                // composicion: una por asiento
    std::vector<std::string> jugadasRecientes_;    // informacion publica (no se serializa)
    ResultadoPartida resultado_;                   // valido cuando isTerminada()

    std::vector<OpcionDomino> calcularOpciones(const ManoDomino& mano) const;
    void seleccionarApertura(std::size_t& asiento, std::size_t& indiceFicha) const;
    void registrarJugadaReciente(const std::string& texto);
    bool evaluarFin(std::size_t asientoQueJugo);
    void calcularResultado(bool sinFichas, std::size_t asientoGanador);
};

#endif

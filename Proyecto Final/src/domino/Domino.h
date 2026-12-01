#ifndef DOMINO_H
#define DOMINO_H

#include <string>
#include <vector>

#include "../juegos/Juego.h"

// STUB compilable: valida el ciclo de vida (crear, jugar turnos, abandonar, liberar).
// Las reglas reales (fichas, cadena, reserva, robo, fin) se implementan en la siguiente entrega.
class Domino : public Juego {
public:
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
    void serializar(std::vector<std::string>& lineas) const override;
    bool deserializar(const std::vector<std::string>& lineas, std::string& error) override;

protected:
    std::string describirManoActual() const override;
};

#endif

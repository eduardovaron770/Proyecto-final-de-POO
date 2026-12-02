#ifndef SCRABBLE_H
#define SCRABBLE_H

#include <string>
#include <vector>

#include "../juegos/Juego.h"

class Diccionario;

// STUB compilable. Las reglas reales (tablero 10x10, bolsa, validacion, puntaje) llegan
// en la siguiente entrega.
class Scrabble : public Juego {
public:
    // "diccionario" es una asociacion NO propietaria: Scrabble nunca lo libera.
    explicit Scrabble(const Diccionario* diccionario);
    ~Scrabble() override;

    const Diccionario* getDiccionario() const;

    TipoJuego getTipo() const override;
    std::string getNombre() const override;
    std::string getInstrucciones() const override;
    bool isDisponible(std::string& motivo) const override;   // exige diccionario cargado
    bool puedeIniciar(std::string& motivo) const override;
    void iniciarPartida(Consola& consola) override;
    ResultadoTurno ejecutarAccion(Consola& consola) override;
    ResultadoPartida getResultado() const override;
    void mostrarEstadoPublico(Consola& consola) const override;
    void mostrarResultadoFinal(Consola& consola) const override;
    void serializar(std::vector<std::string>& lineas) const override;
    bool deserializar(const std::vector<std::string>& lineas, std::string& error) override;

protected:
    std::string describirManoActual() const override;

private:
    const Diccionario* diccionario_;
};

#endif

#ifndef TABLERO_SCRABBLE_H
#define TABLERO_SCRABBLE_H

#include "FichaScrabble.h"
#include "Diccionario.h"
#include <string>
#include <vector>

enum class TipoBonoCasilla {
    NINGUNO = 0,
    DOBLE_LETRA = 1,
    TRIPLE_LETRA = 2,
    DOBLE_PALABRA = 3,
    TRIPLE_PALABRA = 4
};

struct JugadaScrabble {
    int filaInicio;      // 0..9
    int colInicio;       // 0..9
    char direccion;      // 'H' o 'V'
    std::string palabra; // Palabra completa resultante en la linea principal

    JugadaScrabble()
        : filaInicio(0), colInicio(0), direccion('H'), palabra("") {}

    JugadaScrabble(int f, int c, char d, const std::string& p)
        : filaInicio(f), colInicio(c), direccion(d), palabra(p) {}
};

struct ResultadoEvaluacionJugada {
    bool valida;
    int puntajeTotal;
    std::string mensajeError;
    std::vector<char> letrasRequeridasDeMano;
    std::vector<std::string> palabrasFormadas;

    ResultadoEvaluacionJugada() : valida(false), puntajeTotal(0), mensajeError("") {}
};

class TableroScrabble {
public:
    static const int DIMENSION = 10;

private:
    char letras[DIMENSION][DIMENSION];
    TipoBonoCasilla bonos[DIMENSION][DIMENSION];

    void inicializarMapaBonos();
    std::string etiquetaBono(TipoBonoCasilla bono, int f, int c) const;

public:
    TableroScrabble();

    void limpiar();
    bool esPosicionValida(int fila, int col) const;
    bool estaVacio() const;
    bool tieneFicha(int fila, int col) const;
    char obtenerLetra(int fila, int col) const;
    TipoBonoCasilla obtenerBono(int fila, int col) const;
    bool esTopologicamenteValido() const;
    bool validarPalabras(const Diccionario& diccionario) const;

    ResultadoEvaluacionJugada evaluarJugada(const JugadaScrabble& jugada,
                                           const Diccionario& diccionario) const;
    bool aplicarJugada(const JugadaScrabble& jugada);

    void imprimir() const;
    std::string serializar() const;
    bool deserializar(const std::vector<std::string>& filasTexto);
};

#endif // TABLERO_SCRABBLE_H

#ifndef FICHA_SCRABBLE_H
#define FICHA_SCRABBLE_H

#include <string>

class FichaScrabble {
private:
    char letra;
    int puntos;

public:
    FichaScrabble();
    FichaScrabble(char letra, int puntos);

    char getLetra() const;
    int getPuntos() const;
    bool esValida() const;

    static int obtenerPuntosPorLetra(char letra);
    std::string aTexto() const;
    std::string serializar() const;
    static bool deserializar(const std::string& texto, FichaScrabble& salida);
};

#endif // FICHA_SCRABBLE_H



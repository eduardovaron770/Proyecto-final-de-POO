#ifndef CONSOLA_H
#define CONSOLA_H

#include <iosfwd>
#include <string>

// Unica clase que lee y escribe por terminal.
class Consola {
public:
    Consola(std::istream& entrada, std::ostream& salida);
    Consola(const Consola&) = delete;
    Consola& operator=(const Consola&) = delete;

    void limpiarPantalla();
    void escribir(const std::string& texto);
    void escribirLinea(const std::string& texto = "");

    // Lee una linea (sin espacios en los extremos). false si la entrada se cerro (EOF).
    bool leerLinea(std::string& linea);

    // Pide un entero en [minimo, maximo] y reintenta hasta que sea valido.
    // ok = false si la entrada se cerro antes de obtener un valor.
    int leerEntero(const std::string& pregunta, int minimo, int maximo, bool& ok);

    // Muestra el mensaje y espera ENTER. false si la entrada se cerro.
    bool confirmar(const std::string& mensaje);

    bool isEntradaCerrada() const;

private:
    std::istream& entrada_;
    std::ostream& salida_;
    bool entradaCerrada_;

    void limpiarEstadoEntrada();
};

#endif

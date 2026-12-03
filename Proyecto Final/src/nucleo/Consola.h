#ifndef CONSOLA_H
#define CONSOLA_H

#include <string>
#include <vector>
#include <stdexcept>

class EntradaFinalizada : public std::runtime_error {
public:
    EntradaFinalizada() : std::runtime_error("Fin de entrada (EOF).") {}
};

class Consola {
public:
    static void limpiarBuffer();
    static void limpiarPantalla();
    static void pausar();
    static void imprimirTitulo(const std::string& titulo);
    static void imprimirSeparador();
    static void imprimirMensaje(const std::string& mensaje);
    static void imprimirError(const std::string& error);

    static int leerEnteroEnRango(const std::string& prompt, int minimo, int maximo);
    static std::string leerCadenaNoVacia(const std::string& prompt);
    static std::string leerAliasValido(const std::string& prompt);
    static std::string leerNombreValido(const std::string& prompt);
    static bool leerConfirmacion(const std::string& prompt);
    static std::string aMayusculas(const std::string& texto);
    static std::string recortarEspacios(const std::string& texto);
    static std::vector<std::string> dividir(const std::string& texto, char delimitador);
    static bool esEnteroValido(const std::string& texto, int& salida);
    static std::string obtenerFechaHoraActual();
};

#endif // CONSOLA_H

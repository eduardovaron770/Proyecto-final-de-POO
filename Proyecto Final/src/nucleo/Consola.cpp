#include "Consola.h"
#include <iostream>
#include <limits>
#include <cctype>
#include <sstream>
#include <ctime>
#include <cstdio>
#include <cstdlib>

void Consola::limpiarBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void Consola::limpiarPantalla() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[1;1H";
#endif
    std::cout << "\n============================================================\n";
    std::cout << "             [PANTALLA LIMPIA - CAMBIO DE TURNO]            \n";
    std::cout << "============================================================\n";
}

void Consola::pausar() {
    std::cout << "\nPresione ENTER para continuar...";
    std::string dummy;
    if (!std::getline(std::cin, dummy)) {
        if (std::cin.eof()) {
            std::exit(0);
        }
        std::cin.clear();
    }
}

void Consola::imprimirTitulo(const std::string& titulo) {
    std::cout << "\n============================================================\n";
    std::cout << "  " << titulo << "\n";
    std::cout << "============================================================\n";
}

void Consola::imprimirSeparador() {
    std::cout << "------------------------------------------------------------\n";
}

void Consola::imprimirMensaje(const std::string& mensaje) {
    std::cout << mensaje << "\n";
}

void Consola::imprimirError(const std::string& error) {
    std::cout << "[ERROR] " << error << "\n";
}

bool Consola::esEnteroValido(const std::string& texto, int& salida) {
    std::string limpio = recortarEspacios(texto);
    if (limpio.empty()) {
        return false;
    }

    size_t inicio = 0;
    if (limpio[0] == '-' || limpio[0] == '+') {
        if (limpio.size() == 1) {
            return false;
        }
        inicio = 1;
    }

    for (size_t i = inicio; i < limpio.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(limpio[i]))) {
            return false;
        }
    }

    std::istringstream iss(limpio);
    long long valor = 0;
    iss >> valor;
    if (iss.fail() || valor < -2147483647LL || valor > 2147483647LL) {
        return false;
    }

    salida = static_cast<int>(valor);
    return true;
}

int Consola::leerEnteroEnRango(const std::string& prompt, int minimo, int maximo) {
    while (true) {
        std::cout << prompt;
        std::string linea;
        if (!std::getline(std::cin, linea)) {
            if (std::cin.eof()) {
                imprimirError("Fin de flujo de entrada detectado (EOF). Terminando ejecucion.");
                std::exit(0);
            }
            std::cin.clear();
            continue;
        }

        int valor = 0;
        if (!esEnteroValido(linea, valor)) {
            imprimirError("Entrada invalida. Debe ingresar un numero entero.");
            continue;
        }

        if (valor < minimo || valor > maximo) {
            std::ostringstream oss;
            oss << "El valor debe estar entre " << minimo << " y " << maximo << ".";
            imprimirError(oss.str());
            continue;
        }

        return valor;
    }
}

std::string Consola::leerCadenaNoVacia(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string linea;
        if (!std::getline(std::cin, linea)) {
            if (std::cin.eof()) {
                imprimirError("Fin de flujo de entrada detectado (EOF). Terminando ejecucion.");
                std::exit(0);
            }
            std::cin.clear();
            continue;
        }

        std::string limpio = recortarEspacios(linea);
        if (limpio.empty()) {
            imprimirError("La entrada no puede estar vacia.");
            continue;
        }

        return limpio;
    }
}

std::string Consola::leerAliasValido(const std::string& prompt) {
    while (true) {
        std::string alias = leerCadenaNoVacia(prompt);
        if (alias.size() < 2 || alias.size() > 16) {
            imprimirError("El identificador debe tener entre 2 y 16 caracteres.");
            continue;
        }

        bool valido = true;
        for (size_t i = 0; i < alias.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(alias[i]);
            if (!std::isalnum(c) && alias[i] != '_') {
                valido = false;
                break;
            }
        }

        if (!valido) {
            imprimirError("El identificador solo puede contener letras, numeros y guion bajo (_).");
            continue;
        }

        return alias;
    }
}

std::string Consola::leerNombreValido(const std::string& prompt) {
    while (true) {
        std::string nombre = leerCadenaNoVacia(prompt);
        if (nombre.size() < 2 || nombre.size() > 40) {
            imprimirError("El nombre debe tener entre 2 y 40 caracteres.");
            continue;
        }

        if (nombre.find('|') != std::string::npos) {
            imprimirError("El nombre no puede contener el caracter '|'.");
            continue;
        }

        return nombre;
    }
}

bool Consola::leerConfirmacion(const std::string& prompt) {
    while (true) {
        std::string resp = aMayusculas(leerCadenaNoVacia(prompt + " (S/N): "));
        if (resp == "S" || resp == "SI") {
            return true;
        }
        if (resp == "N" || resp == "NO") {
            return false;
        }
        imprimirError("Responda con S o N.");
    }
}

std::string Consola::aMayusculas(const std::string& texto) {
    std::string resultado = texto;
    for (size_t i = 0; i < resultado.size(); ++i) {
        resultado[i] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(resultado[i]))
        );
    }
    return resultado;
}

std::string Consola::recortarEspacios(const std::string& texto) {
    size_t inicio = 0;
    while (inicio < texto.size() &&
           std::isspace(static_cast<unsigned char>(texto[inicio]))) {
        ++inicio;
    }

    size_t fin = texto.size();
    while (fin > inicio &&
           std::isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        --fin;
    }

    return texto.substr(inicio, fin - inicio);
}

std::vector<std::string> Consola::dividir(const std::string& texto, char delimitador) {
    std::vector<std::string> partes;
    std::string actual;
    for (size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] == delimitador) {
            partes.push_back(actual);
            actual.clear();
        } else {
            actual.push_back(texto[i]);
        }
    }
    partes.push_back(actual);
    return partes;
}

std::string Consola::obtenerFechaHoraActual() {
    std::time_t ahora = std::time(nullptr);
    std::tm* tmLocal = std::localtime(&ahora);
    if (tmLocal == nullptr) {
        return "2026-01-01 00:00:00";
    }

    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d:%02d",
                  tmLocal->tm_year + 1900,
                  tmLocal->tm_mon + 1,
                  tmLocal->tm_mday,
                  tmLocal->tm_hour,
                  tmLocal->tm_min,
                  tmLocal->tm_sec);
    return std::string(buffer);
}



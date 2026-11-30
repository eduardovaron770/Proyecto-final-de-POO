#include "Consola.h"

#include <cstdlib>
#include <iostream>

using namespace std;

namespace {

string recortar(const string& texto) {
    size_t inicio = 0;
    size_t fin = texto.size();
    while (inicio < fin && (texto[inicio] == ' ' || texto[inicio] == '\t' ||
                            texto[inicio] == '\r' || texto[inicio] == '\n')) {
        ++inicio;
    }
    while (fin > inicio && (texto[fin - 1] == ' ' || texto[fin - 1] == '\t' ||
                            texto[fin - 1] == '\r' || texto[fin - 1] == '\n')) {
        --fin;
    }
    return texto.substr(inicio, fin - inicio);
}

// Convierte texto a entero sin lanzar excepciones. Acepta signo opcional y hasta 9 digitos.
bool convertirEntero(const string& texto, int& valor) {
    if (texto.empty()) {
        return false;
    }
    size_t posicion = 0;
    bool negativo = false;
    if (texto[0] == '-') {
        negativo = true;
        posicion = 1;
    }
    if (posicion >= texto.size() || texto.size() - posicion > 9) {
        return false;
    }
    int acumulado = 0;
    for (; posicion < texto.size(); ++posicion) {
        if (texto[posicion] < '0' || texto[posicion] > '9') {
            return false;
        }
        acumulado = acumulado * 10 + (texto[posicion] - '0');
    }
    valor = negativo ? -acumulado : acumulado;
    return true;
}

}  // namespace

Consola::Consola(istream& entrada, ostream& salida)
    : entrada_(entrada), salida_(salida), entradaCerrada_(false) {}

void Consola::limpiarEstadoEntrada() {
    if (!entrada_.eof() && entrada_.fail()) {
        entrada_.clear();
    }
}

void Consola::limpiarPantalla() {
    salida_.flush();
    if (&salida_ == &cout) {
#ifdef _WIN32
        int resultadoSistema = system("cls");
        (void)resultadoSistema;
#else
        salida_ << "\033[2J\033[H";
#endif
    } else {
        for (int i = 0; i < 40; ++i) {
            salida_ << '\n';
        }
    }
    salida_.flush();
}

void Consola::escribir(const string& texto) {
    salida_ << texto;
    salida_.flush();
}

void Consola::escribirLinea(const string& texto) {
    salida_ << texto << '\n';
    salida_.flush();
}

bool Consola::leerLinea(string& linea) {
    if (entradaCerrada_) {
        linea.clear();
        return false;
    }
    limpiarEstadoEntrada();
    string cruda;
    if (!getline(entrada_, cruda)) {
        entradaCerrada_ = true;
        linea.clear();
        return false;
    }
    linea = recortar(cruda);
    return true;
}

int Consola::leerEntero(const string& pregunta, int minimo, int maximo, bool& ok) {
    ok = false;
    if (minimo > maximo) {
        return minimo;
    }
    string linea;
    while (true) {
        escribir(pregunta + " [" + to_string(minimo) + "-" + to_string(maximo) + "]: ");
        if (!leerLinea(linea)) {
            return minimo;
        }
        int valor = 0;
        if (convertirEntero(linea, valor) && valor >= minimo && valor <= maximo) {
            ok = true;
            return valor;
        }
        escribirLinea("Entrada invalida. Escriba un numero entre " + to_string(minimo) +
                      " y " + to_string(maximo) + ".");
    }
}

bool Consola::confirmar(const string& mensaje) {
    escribir(mensaje);
    string descartada;
    return leerLinea(descartada);
}

bool Consola::isEntradaCerrada() const {
    return entradaCerrada_;
}

#ifndef DICCIONARIO_H
#define DICCIONARIO_H

#include <string>
#include <unordered_set>

class Diccionario {
private:
    std::unordered_set<std::string> palabras;

public:
    Diccionario();

    bool cargarDesdeArchivo(const std::string& rutaArchivo);
    bool contienePalabra(const std::string& palabra) const;
    size_t cantidadPalabras() const;
    bool estaVacio() const;
    void limpiar();
};

#endif // DICCIONARIO_H



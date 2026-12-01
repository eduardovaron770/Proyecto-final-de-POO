#ifndef DICCIONARIO_H
#define DICCIONARIO_H

#include <cstddef>
#include <string>
#include <unordered_set>

// Palabras validas de Scrabble, cargadas de un .txt (una palabra por linea).
class Diccionario {
public:
    Diccionario();

    // Normaliza a MAYUSCULAS e ignora lineas vacias o con caracteres fuera de A-Z.
    // Devuelve false (y el motivo en "error") si no se pudo abrir o no hay palabras validas.
    bool cargar(const std::string& ruta, std::string& error);

    bool contiene(const std::string& palabraMayusculas) const;
    bool isCargado() const;
    std::size_t getTamano() const;
    std::size_t getLineasIgnoradas() const;

private:
    std::unordered_set<std::string> palabras_;
    bool cargado_;
    std::size_t ignoradas_;
};

#endif

#ifndef PERFIL_H
#define PERFIL_H

#include <map>
#include <string>

#include "Tipos.h"

// Identidad persistente de un jugador registrado y sus estadisticas por juego.
class Perfil {
public:
    Perfil(const std::string& id, const std::string& nombre);

    const std::string& getId() const;
    const std::string& getNombre() const;
    bool setNombre(const std::string& nombre);   // valida formato (1..30 chars, sin | , ;)
    const ResumenJuego& getResumen(TipoJuego juego) const;

    // Incrementa "terminadas" y la categoria correspondiente.
    void registrarResultado(TipoJuego juego, Veredicto veredicto);

    // Solo para cargar desde archivo. Rechaza resumenes incoherentes o negativos.
    bool fijarResumen(TipoJuego juego, const ResumenJuego& resumen);

private:
    std::string id_;
    std::string nombre_;
    std::map<TipoJuego, ResumenJuego> resumenes_;
};

#endif

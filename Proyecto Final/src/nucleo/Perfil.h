#ifndef PERFIL_H
#define PERFIL_H

#include <string>

class Perfil {
private:
    std::string alias;
    std::string nombre;
    std::string fechaRegistro;

public:
    Perfil();
    Perfil(const std::string& alias, const std::string& nombre, const std::string& fechaRegistro);

    const std::string& getAlias() const;
    const std::string& getNombre() const;
    const std::string& getFechaRegistro() const;

    void setAlias(const std::string& nuevoAlias);
    void setNombre(const std::string& nuevoNombre);
    void setFechaRegistro(const std::string& nuevaFecha);

    std::string serializar() const;
    static bool deserializar(const std::string& linea, Perfil& salida);
};

#endif // PERFIL_H



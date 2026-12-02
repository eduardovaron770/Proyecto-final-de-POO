#ifndef REPOSITORIO_JUGADORES_H
#define REPOSITORIO_JUGADORES_H

#include <string>

#include "GestorArchivos.h"

class RegistroJugadores;

// Lee y escribe datos/jugadores.txt  (formato: #CJM|JUGADORES|v1 ... #FIN|checksum).
//   N|<cantidad>
//   <ID>|<nombre>
class RepositorioJugadores {
public:
    // "archivos" es una asociacion NO propietaria.
    explicit RepositorioJugadores(GestorArchivos& archivos);

    // Carga los perfiles al registro. "mensaje" queda listo para mostrarse (puede ser vacio).
    // NO_EXISTE: inicio limpio sin mensaje. VACIO/CORRUPTO: aviso y el sistema continua.
    // Las lineas invalidas de un archivo valido se descartan con aviso.
    ContenidoArchivo::Estado cargar(RegistroJugadores& registro, std::string& mensaje);

    // Escritura atomica. Si lo leido estaba danado o se descartaron lineas, antes de la
    // primera escritura se conserva una copia del archivo original (*.corrupto).
    bool guardar(const RegistroJugadores& registro, std::string& mensaje);

    bool isProtegido() const;

private:
    GestorArchivos& archivos_;
    bool protegido_;
};

#endif

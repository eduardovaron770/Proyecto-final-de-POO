#ifndef GESTOR_ARCHIVOS_H
#define GESTOR_ARCHIVOS_H

#include <cstdint>
#include <string>
#include <vector>

// Resultado de leer un archivo plano con marco #CJM|TIPO|vN ... #FIN|checksum.
struct ContenidoArchivo {
    enum class Estado { OK, NO_EXISTE, VACIO, CORRUPTO };
    Estado estado = Estado::NO_EXISTE;
    std::vector<std::string> cuerpo;   // lineas entre encabezado y pie (solo si estado == OK)
    std::string detalle;               // causa del problema o aviso de recuperacion
};

// Acceso de bajo nivel a la carpeta de datos: lectura validada y escritura atomica.
class GestorArchivos {
public:
    explicit GestorArchivos(const std::string& carpeta);

    const std::string& getCarpeta() const;
    bool setCarpeta(const std::string& carpeta);   // rechaza cadena vacia

    std::string getRuta(const std::string& nombre) const;
    bool existe(const std::string& nombre) const;

    // Clasifica el archivo: NO_EXISTE, VACIO, OK o CORRUPTO (nunca modifica nada en disco).
    ContenidoArchivo leerValidado(const std::string& nombre, const std::string& tipo,
                                  int version) const;

    // Escribe a <archivo>.tmp, relee y verifica, y solo entonces reemplaza el archivo vigente
    // (con copia .bak temporal). Si algo falla, el archivo anterior permanece intacto.
    bool escribirAtomico(const std::string& nombre, const std::string& tipo, int version,
                         const std::vector<std::string>& cuerpo, std::string& error) const;

    // Renombra "nombre" a nombre+sufijo (agregando un numero si ya existe) para conservar un
    // archivo danado antes de sobrescribirlo. "destino" recibe el nuevo nombre (vacio si el
    // archivo no existia). false si no se pudo apartar.
    bool apartarArchivo(const std::string& nombre, const std::string& sufijo,
                        std::string& destino) const;

    // Utilidades de texto para los formatos de archivo.
    static std::vector<std::string> dividir(const std::string& texto, char separador);
    static bool aEntero(const std::string& texto, int& valor);   // hasta 9 digitos, signo opcional

    // FNV-1a de 32 bits sobre los bytes de "datos".
    static std::uint32_t checksum(const std::string& datos);
    static std::string aHexadecimal(std::uint32_t valor);   // 8 digitos en minusculas

private:
    std::string carpeta_;

    ContenidoArchivo leerRuta(const std::string& ruta, const std::string& tipo,
                              int version) const;
};

#endif

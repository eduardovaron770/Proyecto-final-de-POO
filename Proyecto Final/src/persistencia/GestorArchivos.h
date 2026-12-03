#ifndef GESTOR_ARCHIVOS_H
#define GESTOR_ARCHIVOS_H

#include <string>
#include <vector>
#include <cstdint>

class GestorArchivos {
public:
    static uint32_t calcularChecksum(const std::string& contenido);
    static std::string formatearHex(uint32_t valor);
    static bool parsearHex(const std::string& texto, uint32_t& salida);

    static bool guardarConRespaldo(const std::string& rutaFinal,
                                   const std::string& cuerpoDatos);

    static bool leerConRecuperacion(const std::string& rutaFinal,
                                    std::vector<std::string>& lineasDatos,
                                    bool& recuperadoDesdeBackup,
                                    std::string& mensajeError);

    static bool existeArchivo(const std::string& ruta);
    static bool eliminarArchivoYRespaldo(const std::string& rutaFinal);

private:
    static bool leerYValidarUnArchivo(const std::string& ruta,
                                      std::vector<std::string>& lineasDatos);
};

#endif // GESTOR_ARCHIVOS_H



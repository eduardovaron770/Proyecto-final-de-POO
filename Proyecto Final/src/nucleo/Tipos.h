#ifndef TIPOS_H
#define TIPOS_H

#include <cstddef>
#include <string>
#include <vector>

// Declaraciones adelantadas: se implementan en entregas posteriores.
class ManoDomino;
class CadenaDomino;
class ManoScrabble;
class TableroScrabble;

enum class TipoJuego { DOMINO = 0, SCRABBLE = 1 };
enum class Veredicto { VICTORIA, EMPATE, DERROTA };
enum class ComandoTurno { ACTUAR, GUARDAR, ABANDONAR };
enum class TipoCasilla { NORMAL, DL, TL, DP, TP };
enum class Extremo { IZQUIERDO, DERECHO };

// Estadisticas de un jugador en un juego.
struct ResumenJuego {
    int terminadas = 0;
    int victorias = 0;
    int empates = 0;
    int derrotas = 0;
    bool isCoherente() const { return terminadas == victorias + empates + derrotas; }
};

// Resultado de ejecutar un turno completo.
struct ResultadoTurno {
    enum class Estado { CONTINUA, TERMINADA, INTERRUMPIDA };
    Estado estado = Estado::CONTINUA;
    std::string mensaje;
};

// Resultado de un jugador (asiento) al terminar la partida.
struct ResultadoJugador {
    std::size_t asiento = 0;
    int puntaje = 0;        // Scrabble: puntos obtenidos. Domino: 0
    int sumaRestante = 0;   // Domino: suma de la mano. Scrabble: valor de letras restantes
    Veredicto veredicto = Veredicto::DERROTA;
    int getPuntajeFinal() const { return puntaje - sumaRestante; }
};

struct ResultadoPartida {
    std::string motivo;
    std::vector<ResultadoJugador> jugadores;   // uno por asiento
};

// ---- Domino ----
struct OpcionDomino {
    std::size_t indiceFicha = 0;
    Extremo extremo = Extremo::IZQUIERDO;
};

// Vista de solo lectura para que un Jugador decida. Los punteros NO son propietarios.
struct ContextoDomino {
    const ManoDomino* mano = nullptr;
    const CadenaDomino* cadena = nullptr;
    std::size_t fichasEnReserva = 0;
    const std::vector<OpcionDomino>* opciones = nullptr;   // todas validas, no vacias
};

// ---- Scrabble ----
struct ContextoScrabble {
    const ManoScrabble* mano = nullptr;
    const TableroScrabble* tablero = nullptr;
    std::size_t letrasEnBolsa = 0;
};

struct JugadaScrabble {
    bool pasar = false;
    int fila = 0;          // 1..10
    int columna = 0;       // 1..10
    char sentido = 'H';    // 'H' o 'V'
    std::string palabra;   // letras A-Z del segmento (incluye letras ya colocadas)
};

#endif

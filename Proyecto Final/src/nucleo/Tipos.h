#ifndef TIPOS_H
#define TIPOS_H

#include <string>
#include <vector>

enum class TipoJuego {
    NINGUNO = 0,
    DOMINO = 1,
    SCRABBLE = 2
};

enum class TipoJugador {
    HUMANO = 1,
    BOT = 2
};

enum class EstadoPartida {
    NO_INICIADA = 0,
    EN_CURSO = 1,
    PAUSADA = 2,
    FINALIZADA = 3
};

struct EstadisticaJugador {
    std::string alias;
    int partidasJugadasDomino;
    int partidasGanadasDomino;
    int partidasEmpatadasDomino;
    int partidasPerdidasDomino;
    int puntosAcumuladosDomino;

    int partidasJugadasScrabble;
    int partidasGanadasScrabble;
    int partidasEmpatadasScrabble;
    int partidasPerdidasScrabble;
    int puntosAcumuladosScrabble;

    EstadisticaJugador()
        : alias(""),
          partidasJugadasDomino(0),
          partidasGanadasDomino(0),
          partidasEmpatadasDomino(0),
          partidasPerdidasDomino(0),
          puntosAcumuladosDomino(0),
          partidasJugadasScrabble(0),
          partidasGanadasScrabble(0),
          partidasEmpatadasScrabble(0),
          partidasPerdidasScrabble(0),
          puntosAcumuladosScrabble(0) {}
};

struct ResultadoJugador {
    std::string alias;
    TipoJugador tipo;
    int puntaje;
    int puntosObtenidos;
    int puntosDescontados;
    bool ganador;
    bool empatado;

    ResultadoJugador()
        : alias(""),
          tipo(TipoJugador::HUMANO),
          puntaje(0),
          puntosObtenidos(0),
          puntosDescontados(0),
          ganador(false),
          empatado(false) {}

    ResultadoJugador(const std::string& a, TipoJugador t, int p, bool g, bool e = false,
                     int obtenidos = 0, int descontados = 0)
        : alias(a),
          tipo(t),
          puntaje(p),
          puntosObtenidos(obtenidos),
          puntosDescontados(descontados),
          ganador(g),
          empatado(e) {}
};

struct ResultadoPartida {
    TipoJuego tipoJuego;
    std::string motivoFin;
    std::vector<ResultadoJugador> resultados;

    ResultadoPartida() : tipoJuego(TipoJuego::NINGUNO), motivoFin("") {}
};

struct InfoRanura {
    int ranura;
    bool ocupada;
    std::string nombrePartida;
    TipoJuego tipoJuego;
    std::string fechaGuardado;
    std::string turnoPendiente;
    int numeroJugadores;
    std::vector<std::string> participantes;

    InfoRanura()
        : ranura(0),
          ocupada(false),
          nombrePartida(""),
          tipoJuego(TipoJuego::NINGUNO),
          fechaGuardado(""),
          turnoPendiente(""),
          numeroJugadores(0) {}
};

#endif // TIPOS_H



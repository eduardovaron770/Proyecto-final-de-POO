#include "TableroScrabble.h"
#include "../nucleo/Consola.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>
#include <queue>
#include <utility>

TableroScrabble::TableroScrabble() {
    inicializarMapaBonos();
    limpiar();
}

void TableroScrabble::inicializarMapaBonos() {
    for (int f = 0; f < DIMENSION; ++f) {
        for (int c = 0; c < DIMENSION; ++c) {
            bonos[f][c] = TipoBonoCasilla::NINGUNO;
        }
    }

    // Anexo B: La casilla inicial (5,5) [indices 4,4] es normal (NINGUNO).

    // Triple Palabra (TP): (1,1), (1,10), (10,1), (10,10) -> 0-based:
    bonos[0][0] = TipoBonoCasilla::TRIPLE_PALABRA;
    bonos[0][9] = TipoBonoCasilla::TRIPLE_PALABRA;
    bonos[9][0] = TipoBonoCasilla::TRIPLE_PALABRA;
    bonos[9][9] = TipoBonoCasilla::TRIPLE_PALABRA;

    // Doble Palabra (DP): (2,2), (2,9), (3,3), (3,8), (8,3), (8,8), (9,2), (9,9) -> 0-based:
    bonos[1][1] = TipoBonoCasilla::DOBLE_PALABRA;
    bonos[1][8] = TipoBonoCasilla::DOBLE_PALABRA;
    bonos[2][2] = TipoBonoCasilla::DOBLE_PALABRA;
    bonos[2][7] = TipoBonoCasilla::DOBLE_PALABRA;
    bonos[7][2] = TipoBonoCasilla::DOBLE_PALABRA;
    bonos[7][7] = TipoBonoCasilla::DOBLE_PALABRA;
    bonos[8][1] = TipoBonoCasilla::DOBLE_PALABRA;
    bonos[8][8] = TipoBonoCasilla::DOBLE_PALABRA;

    // Triple Letra (TL): (2,5), (2,6), (5,2), (6,2), (5,9), (6,9), (9,5), (9,6) -> 0-based:
    bonos[1][4] = TipoBonoCasilla::TRIPLE_LETRA;
    bonos[1][5] = TipoBonoCasilla::TRIPLE_LETRA;
    bonos[4][1] = TipoBonoCasilla::TRIPLE_LETRA;
    bonos[5][1] = TipoBonoCasilla::TRIPLE_LETRA;
    bonos[4][8] = TipoBonoCasilla::TRIPLE_LETRA;
    bonos[5][8] = TipoBonoCasilla::TRIPLE_LETRA;
    bonos[8][4] = TipoBonoCasilla::TRIPLE_LETRA;
    bonos[8][5] = TipoBonoCasilla::TRIPLE_LETRA;

    // Doble Letra (DL): (1,4), (1,7), (4,1), (7,1), (4,10), (7,10), (10,4), (10,7) -> 0-based:
    bonos[0][3] = TipoBonoCasilla::DOBLE_LETRA;
    bonos[0][6] = TipoBonoCasilla::DOBLE_LETRA;
    bonos[3][0] = TipoBonoCasilla::DOBLE_LETRA;
    bonos[6][0] = TipoBonoCasilla::DOBLE_LETRA;
    bonos[3][9] = TipoBonoCasilla::DOBLE_LETRA;
    bonos[6][9] = TipoBonoCasilla::DOBLE_LETRA;
    bonos[9][3] = TipoBonoCasilla::DOBLE_LETRA;
    bonos[9][6] = TipoBonoCasilla::DOBLE_LETRA;
}

void TableroScrabble::limpiar() {
    for (int f = 0; f < DIMENSION; ++f) {
        for (int c = 0; c < DIMENSION; ++c) {
            letras[f][c] = '.';
        }
    }
}

bool TableroScrabble::esPosicionValida(int fila, int col) const {
    return fila >= 0 && fila < DIMENSION && col >= 0 && col < DIMENSION;
}

bool TableroScrabble::estaVacio() const {
    for (int f = 0; f < DIMENSION; ++f) {
        for (int c = 0; c < DIMENSION; ++c) {
            if (letras[f][c] != '.') {
                return false;
            }
        }
    }
    return true;
}

bool TableroScrabble::tieneFicha(int fila, int col) const {
    if (!esPosicionValida(fila, col)) {
        return false;
    }
    return letras[fila][col] != '.';
}

char TableroScrabble::obtenerLetra(int fila, int col) const {
    if (!esPosicionValida(fila, col)) {
        return '.';
    }
    return letras[fila][col];
}

TipoBonoCasilla TableroScrabble::obtenerBono(int fila, int col) const {
    if (!esPosicionValida(fila, col)) {
        return TipoBonoCasilla::NINGUNO;
    }
    return bonos[fila][col];
}

bool TableroScrabble::esTopologicamenteValido() const {
    if (estaVacio()) {
        return true;
    }

    // La casilla central (5,5 -> indices 4,4) debe estar ocupada siempre que haya fichas
    if (letras[4][4] == '.') {
        return false;
    }

    int totalOcupadas = 0;
    for (int f = 0; f < DIMENSION; ++f) {
        for (int c = 0; c < DIMENSION; ++c) {
            if (letras[f][c] != '.') {
                totalOcupadas += 1;
            }
        }
    }

    // Toda palabra inicial requiere al menos 2 letras
    if (totalOcupadas < 2) {
        return false;
    }

    bool visitado[DIMENSION][DIMENSION];
    for (int f = 0; f < DIMENSION; ++f) {
        for (int c = 0; c < DIMENSION; ++c) {
            visitado[f][c] = false;
        }
    }

    std::queue<std::pair<int, int> > cola;
    cola.push(std::make_pair(4, 4));
    visitado[4][4] = true;
    int alcanzadas = 0;

    const int df[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (!cola.empty()) {
        std::pair<int, int> actual = cola.front();
        cola.pop();
        alcanzadas += 1;

        for (int d = 0; d < 4; ++d) {
            int nf = actual.first + df[d];
            int nc = actual.second + dc[d];
            if (esPosicionValida(nf, nc) &&
                !visitado[nf][nc] &&
                letras[nf][nc] != '.') {
                visitado[nf][nc] = true;
                cola.push(std::make_pair(nf, nc));
            }
        }
    }

    return alcanzadas == totalOcupadas;
}

bool TableroScrabble::validarPalabras(const Diccionario& diccionario) const {
    // Al recuperar una partida, validar cada secuencia completa que exista
    // horizontal o verticalmente. Las secuencias de una sola letra no son palabras.
    for (int f = 0; f < DIMENSION; ++f) {
        int c = 0;
        while (c < DIMENSION) {
            while (c < DIMENSION && letras[f][c] == '.') ++c;
            int inicio = c;
            std::string palabra;
            while (c < DIMENSION && letras[f][c] != '.') {
                palabra.push_back(letras[f][c]);
                ++c;
            }
            if (palabra.size() >= 2 && !diccionario.contienePalabra(palabra)) return false;
            if (c == inicio) ++c;
        }
    }

    for (int c = 0; c < DIMENSION; ++c) {
        int f = 0;
        while (f < DIMENSION) {
            while (f < DIMENSION && letras[f][c] == '.') ++f;
            int inicio = f;
            std::string palabra;
            while (f < DIMENSION && letras[f][c] != '.') {
                palabra.push_back(letras[f][c]);
                ++f;
            }
            if (palabra.size() >= 2 && !diccionario.contienePalabra(palabra)) return false;
            if (f == inicio) ++f;
        }
    }
    return true;
}

ResultadoEvaluacionJugada TableroScrabble::evaluarJugada(
    const JugadaScrabble& jugada,
    const Diccionario& diccionario) const {
    ResultadoEvaluacionJugada res;

    std::string palabraLimpia = Consola::aMayusculas(Consola::recortarEspacios(jugada.palabra));
    if (palabraLimpia.size() < 2 || palabraLimpia.size() > static_cast<size_t>(DIMENSION)) {
        res.mensajeError = "La palabra debe tener entre 2 y 10 letras.";
        return res;
    }

    for (size_t i = 0; i < palabraLimpia.size(); ++i) {
        if (palabraLimpia[i] < 'A' || palabraLimpia[i] > 'Z') {
            res.mensajeError = "La palabra solo puede contener letras de la A a la Z.";
            return res;
        }
    }

    char dir = static_cast<char>(std::toupper(static_cast<unsigned char>(jugada.direccion)));
    if (dir != 'H' && dir != 'V') {
        res.mensajeError = "La direccion debe ser H (horizontal) o V (vertical).";
        return res;
    }

    int df = (dir == 'V') ? 1 : 0;
    int dc = (dir == 'H') ? 1 : 0;

    int fIni = jugada.filaInicio;
    int cIni = jugada.colInicio;
    int largo = static_cast<int>(palabraLimpia.size());
    int fFin = fIni + df * (largo - 1);
    int cFin = cIni + dc * (largo - 1);

    if (!esPosicionValida(fIni, cIni) || !esPosicionValida(fFin, cFin)) {
        res.mensajeError = "La palabra se sale de los limites del tablero 10x10.";
        return res;
    }

    int fAntes = fIni - df;
    int cAntes = cIni - dc;
    if (esPosicionValida(fAntes, cAntes) && tieneFicha(fAntes, cAntes)) {
        res.mensajeError = "Existen letras adyacentes antes del inicio; incluyalas en la palabra completa.";
        return res;
    }

    int fDespues = fFin + df;
    int cDespues = cFin + dc;
    if (esPosicionValida(fDespues, cDespues) && tieneFicha(fDespues, cDespues)) {
        res.mensajeError = "Existen letras adyacentes despues del final; incluyalas en la palabra completa.";
        return res;
    }

    if (!diccionario.contienePalabra(palabraLimpia)) {
        res.mensajeError = "La palabra '" + palabraLimpia + "' no existe en el diccionario.";
        return res;
    }

    bool tableroInicialVacio = estaVacio();
    bool pasaPorCentro = false;
    bool tocaFichaExistente = false;
    int fichasNuevasColocadas = 0;

    char copiaTablero[DIMENSION][DIMENSION];
    bool esNueva[DIMENSION][DIMENSION];
    for (int f = 0; f < DIMENSION; ++f) {
        for (int c = 0; c < DIMENSION; ++c) {
            copiaTablero[f][c] = letras[f][c];
            esNueva[f][c] = false;
        }
    }

    for (int i = 0; i < largo; ++i) {
        int f = fIni + df * i;
        int c = cIni + dc * i;
        char letraObjetivo = palabraLimpia[static_cast<size_t>(i)];

        if (f == 4 && c == 4) {
            pasaPorCentro = true;
        }

        if (letras[f][c] != '.') {
            if (letras[f][c] != letraObjetivo) {
                std::ostringstream oss;
                oss << "Conflicto en (" << (f + 1) << "," << (c + 1)
                    << "): ya existe '" << letras[f][c] << "' y se intento poner '"
                    << letraObjetivo << "'.";
                res.mensajeError = oss.str();
                return res;
            }
            tocaFichaExistente = true;
        } else {
            copiaTablero[f][c] = letraObjetivo;
            esNueva[f][c] = true;
            fichasNuevasColocadas += 1;
            res.letrasRequeridasDeMano.push_back(letraObjetivo);

            const int vecF[4] = {-1, 1, 0, 0};
            const int vecC[4] = {0, 0, -1, 1};
            for (int v = 0; v < 4; ++v) {
                int nf = f + vecF[v];
                int nc = c + vecC[v];
                if (esPosicionValida(nf, nc) && letras[nf][nc] != '.') {
                    tocaFichaExistente = true;
                }
            }
        }
    }

    if (fichasNuevasColocadas == 0) {
        res.mensajeError = "Debe colocar al menos una ficha nueva desde su atril.";
        return res;
    }

    if (tableroInicialVacio) {
        if (!pasaPorCentro) {
            res.mensajeError = "La primera palabra de la partida debe pasar por la casilla central (5,5).";
            return res;
        }
    } else {
        if (!tocaFichaExistente) {
            res.mensajeError = "La nueva palabra debe conectarse con al menos una ficha ya colocada.";
            return res;
        }
    }

    int puntajePrincipal = 0;
    int multPalabraPrincipal = 1;

    for (int i = 0; i < largo; ++i) {
        int f = fIni + df * i;
        int c = cIni + dc * i;
        int valorLetra = FichaScrabble::obtenerPuntosPorLetra(copiaTablero[f][c]);

        if (esNueva[f][c]) {
            TipoBonoCasilla b = bonos[f][c];
            if (b == TipoBonoCasilla::DOBLE_LETRA) {
                valorLetra *= 2;
            } else if (b == TipoBonoCasilla::TRIPLE_LETRA) {
                valorLetra *= 3;
            } else if (b == TipoBonoCasilla::DOBLE_PALABRA) {
                multPalabraPrincipal *= 2;
            } else if (b == TipoBonoCasilla::TRIPLE_PALABRA) {
                multPalabraPrincipal *= 3;
            }
        }
        puntajePrincipal += valorLetra;
    }
    puntajePrincipal *= multPalabraPrincipal;
    res.palabrasFormadas.push_back(palabraLimpia);

    int puntajeCruzadas = 0;
    int perpF = (dir == 'H') ? 1 : 0;
    int perpC = (dir == 'V') ? 1 : 0;

    for (int i = 0; i < largo; ++i) {
        int f = fIni + df * i;
        int c = cIni + dc * i;
        if (!esNueva[f][c]) {
            continue;
        }

        int inicioF = f;
        int inicioC = c;
        while (esPosicionValida(inicioF - perpF, inicioC - perpC) &&
               copiaTablero[inicioF - perpF][inicioC - perpC] != '.') {
            inicioF -= perpF;
            inicioC -= perpC;
        }

        int finF = f;
        int finC = c;
        while (esPosicionValida(finF + perpF, finC + perpC) &&
               copiaTablero[finF + perpF][finC + perpC] != '.') {
            finF += perpF;
            finC += perpC;
        }

        if (inicioF == finF && inicioC == finC) {
            continue;
        }

        std::string palabraCruzada;
        int sumaCruzada = 0;
        int multCruzada = 1;

        int curF = inicioF;
        int curC = inicioC;
        while (true) {
            char ch = copiaTablero[curF][curC];
            palabraCruzada.push_back(ch);
            int val = FichaScrabble::obtenerPuntosPorLetra(ch);

            if (curF == f && curC == c) {
                TipoBonoCasilla b = bonos[curF][curC];
                if (b == TipoBonoCasilla::DOBLE_LETRA) {
                    val *= 2;
                } else if (b == TipoBonoCasilla::TRIPLE_LETRA) {
                    val *= 3;
                } else if (b == TipoBonoCasilla::DOBLE_PALABRA) {
                    multCruzada *= 2;
                } else if (b == TipoBonoCasilla::TRIPLE_PALABRA) {
                    multCruzada *= 3;
                }
            }

            sumaCruzada += val;
            if (curF == finF && curC == finC) {
                break;
            }
            curF += perpF;
            curC += perpC;
        }

        if (!diccionario.contienePalabra(palabraCruzada)) {
            res.mensajeError = "La palabra cruzada resultante '" + palabraCruzada +
                               "' no es valida en el diccionario.";
            return res;
        }

        res.palabrasFormadas.push_back(palabraCruzada);
        puntajeCruzadas += (sumaCruzada * multCruzada);
    }

    // Seccion 4.3: No se otorgan bonificaciones adicionales por utilizar las siete letras
    res.valida = true;
    res.puntajeTotal = puntajePrincipal + puntajeCruzadas;
    return res;
}

bool TableroScrabble::aplicarJugada(const JugadaScrabble& jugada) {
    std::string palabraLimpia = Consola::aMayusculas(Consola::recortarEspacios(jugada.palabra));
    char dir = static_cast<char>(std::toupper(static_cast<unsigned char>(jugada.direccion)));
    int df = (dir == 'V') ? 1 : 0;
    int dc = (dir == 'H') ? 1 : 0;

    for (size_t i = 0; i < palabraLimpia.size(); ++i) {
        int f = jugada.filaInicio + df * static_cast<int>(i);
        int c = jugada.colInicio + dc * static_cast<int>(i);
        if (!esPosicionValida(f, c)) {
            return false;
        }
        letras[f][c] = palabraLimpia[i];
    }
    return true;
}

std::string TableroScrabble::etiquetaBono(TipoBonoCasilla bono, int f, int c) const {
    if (f == 4 && c == 4) {
        return "**";
    }
    switch (bono) {
        case TipoBonoCasilla::TRIPLE_PALABRA: return "TP";
        case TipoBonoCasilla::DOBLE_PALABRA:  return "DP";
        case TipoBonoCasilla::TRIPLE_LETRA:   return "TL";
        case TipoBonoCasilla::DOBLE_LETRA:    return "DL";
        default:                              return "..";
    }
}

void TableroScrabble::imprimir() const {
    std::cout << "     ";
    for (int c = 0; c < DIMENSION; ++c) {
        std::cout << std::setw(3) << (c + 1) << " ";
    }
    std::cout << "\n    +";
    for (int c = 0; c < DIMENSION; ++c) {
        std::cout << "---+";
    }
    std::cout << "\n";

    for (int f = 0; f < DIMENSION; ++f) {
        std::cout << " " << std::setw(2) << (f + 1) << " |";
        for (int c = 0; c < DIMENSION; ++c) {
            if (letras[f][c] != '.') {
                std::cout << " " << letras[f][c] << " |";
            } else {
                std::cout << " " << etiquetaBono(bonos[f][c], f, c) << "|";
            }
        }
        std::cout << "\n    +";
        for (int c = 0; c < DIMENSION; ++c) {
            std::cout << "---+";
        }
        std::cout << "\n";
    }
    std::cout << "\nLEYENDA DE CASILLAS:\n";
    std::cout << "  [**] Centro (5,5): casilla normal donde debe pasar la primera palabra.\n";
    std::cout << "  [TP] Triple palabra: multiplica por 3 el valor total de la palabra.\n";
    std::cout << "  [DP] Doble palabra: multiplica por 2 el valor total de la palabra.\n";
    std::cout << "  [TL] Triple letra: multiplica por 3 el valor de la ficha nueva.\n";
    std::cout << "  [DL] Doble letra: multiplica por 2 el valor de la ficha nueva.\n";
    std::cout << "  [..] Casilla normal: no aplica multiplicador.\n";
}

std::string TableroScrabble::serializar() const {
    std::ostringstream oss;
    for (int f = 0; f < DIMENSION; ++f) {
        oss << "TABLERO|" << f << "|";
        for (int c = 0; c < DIMENSION; ++c) {
            oss << letras[f][c];
        }
        oss << "\n";
    }
    return oss.str();
}

bool TableroScrabble::deserializar(const std::vector<std::string>& filasTexto) {
    if (filasTexto.size() != static_cast<size_t>(DIMENSION)) {
        return false;
    }

    char matrizTemp[DIMENSION][DIMENSION];
    for (int f = 0; f < DIMENSION; ++f) {
        std::vector<std::string> partes = Consola::dividir(filasTexto[static_cast<size_t>(f)], '|');
        int idxFila = -1;
        if (partes.size() != 3 || partes[0] != "TABLERO" ||
            !Consola::esEnteroValido(partes[1], idxFila) || idxFila != f) {
            return false;
        }

        std::string filaStr = Consola::recortarEspacios(partes[2]);
        if (filaStr.size() != static_cast<size_t>(DIMENSION)) {
            return false;
        }

        for (int c = 0; c < DIMENSION; ++c) {
            char ch = filaStr[static_cast<size_t>(c)];
            if (ch != '.' && (ch < 'A' || ch > 'Z')) {
                return false;
            }
            matrizTemp[f][c] = ch;
        }
    }

    for (int f = 0; f < DIMENSION; ++f) {
        for (int c = 0; c < DIMENSION; ++c) {
            letras[f][c] = matrizTemp[f][c];
        }
    }

    if (!esTopologicamenteValido()) {
        limpiar();
        return false;
    }

    return true;
}

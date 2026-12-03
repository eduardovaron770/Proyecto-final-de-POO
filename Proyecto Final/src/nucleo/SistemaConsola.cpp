#include "SistemaConsola.h"
#include "Consola.h"
#include "FabricaJuegos.h"
#include "../juegos/JugadorHumano.h"
#include "../juegos/JugadorBot.h"
#include <iostream>
#include <iomanip>
#include <sstream>

SistemaConsola::SistemaConsola()
    : repoJugadores("datos/jugadores.txt"),
      repoEstadisticas("datos/estadisticas.txt"),
      repoPartidas("datos", 3),
      partidaActual(nullptr),
      ranuraActiva(0),
      nombrePartidaActiva(""),
      scrabbleDisponible(false),
      ejecutando(false) {}

SistemaConsola::~SistemaConsola() {
    liberarPartidaActual();
}

void SistemaConsola::liberarPartidaActual() {
    if (partidaActual != nullptr) {
        delete partidaActual;
        partidaActual = nullptr;
    }
    ranuraActiva = 0;
    nombrePartidaActiva.clear();
}

void SistemaConsola::inicializarSistema() {
    Consola::imprimirTitulo("INICIALIZANDO CONSOLA DE JUEGOS DE MESA");

    std::string advertencia;
    if (!repoJugadores.cargar(registroJugadores, advertencia)) {
        Consola::imprimirError(advertencia);
    } else if (!advertencia.empty()) {
        Consola::imprimirMensaje("[AVISO] " + advertencia);
    }

    advertencia.clear();
    if (!repoEstadisticas.cargar(servicioEstadisticas, advertencia)) {
        Consola::imprimirError(advertencia);
    } else if (!advertencia.empty()) {
        Consola::imprimirMensaje("[AVISO] " + advertencia);
    }

    const std::vector<Perfil>& perfiles = registroJugadores.obtenerTodos();
    for (size_t i = 0; i < perfiles.size(); ++i) {
        servicioEstadisticas.asegurarJugador(perfiles[i].getAlias());
    }

    if (diccionarioScrabble.cargarDesdeArchivo("datos/diccionario.txt")) {
        scrabbleDisponible = true;
        std::ostringstream oss;
        oss << "Diccionario de Scrabble cargado ("
            << diccionarioScrabble.cantidadPalabras() << " palabras).";
        Consola::imprimirMensaje(oss.str());
    } else {
        scrabbleDisponible = false;
        Consola::imprimirMensaje(
            "[AVISO] No se pudo cargar 'datos/diccionario.txt'. Scrabble quedara deshabilitado."
        );
    }
}

void SistemaConsola::iniciar() {
    inicializarSistema();
    ejecutando = true;

    try {
        while (ejecutando) mostrarMenuPrincipal();
    } catch (const EntradaFinalizada&) {
        ejecutando = false;
        Consola::imprimirMensaje("\nEntrada finalizada. Cerrando la consola de forma segura.");
    }
    Consola::imprimirMensaje("\nGracias por jugar. Hasta pronto.");
}

void SistemaConsola::mostrarInstrucciones() const {
    Consola::imprimirTitulo("INSTRUCCIONES DE USO Y REGLAS OFICIALES");

    std::cout << "[1] FUNCIONAMIENTO GENERAL:\n";
    std::cout << "  - Registre primero los jugadores (ID unico y nombre completo).\n";
    std::cout << "  - Cada partida admite entre 2 y 4 jugadores sin repetir participantes.\n";
    std::cout << "  - Al cambiar de turno entre jugadores humanos, la consola limpiara\n";
    std::cout << "    la vista anterior y pedira confirmacion antes de revelar la mano.\n";
    std::cout << "  - Puede pausar al inicio de su turno para guardar en hasta 3 ranuras.\n\n";

    std::cout << "[2] REGLAS DE DOMINO CON ROBO DE FICHAS:\n";
    std::cout << "  - 28 fichas doble-seis. Se reparten 5 fichas a cada jugador.\n";
    std::cout << "  - Inicia quien posea el doble mas alto y DEBE colocarlo.\n";
    std::cout << "  - Si nadie tiene dobles, inicia quien tenga la ficha de mayor suma\n";
    std::cout << "    (desempata el mayor valor individual) y DEBE colocarla.\n";
    std::cout << "  - Si tiene jugada valida, debe jugar. Si no, roba de una en una de\n";
    std::cout << "    la reserva hasta poder jugar o agotarla. Solo pasa si no hay reserva.\n";
    std::cout << "  - Termina cuando alguien agota sus fichas o todos pasan consecutivamente.\n\n";

    std::cout << "[3] REGLAS DE SCRABBLE ADAPTADO (10x10):\n";
    std::cout << "  - Tablero 10x10 (filas/columnas 1..10). 96 fichas (A-Z, sin comodines).\n";
    std::cout << "  - El jugador inicial se elige al azar. Cada jugador recibe 7 letras.\n";
    std::cout << "  - Acciones permitidas: colocar palabra o pasar. NO se permite cambiar fichas.\n";
    std::cout << "  - La primera palabra debe tener >= 2 letras y pasar por el centro (5,5).\n";
    std::cout << "  - Toda palabra nueva/cruzada debe estar en el diccionario y conectada\n";
    std::cout << "    ortogonalmente. No hay bono extra por usar las 7 letras.\n";
    std::cout << "  - Termina si la bolsa esta vacia y alguien agota su atril, o si todos\n";
    std::cout << "    los participantes pasan consecutivamente (1 ronda completa).\n";
    std::cout << "  - Al final se descuenta el valor de las letras sobrantes en atril\n";
    std::cout << "    (sin transferirlas a otros y permitiendo puntaje final negativo).\n";

    Consola::pausar();
}

void SistemaConsola::mostrarMenuPrincipal() {
    Consola::imprimirTitulo("MENU PRINCIPAL - CONSOLA DE JUEGOS");
    std::cout << "1. Gestionar perfiles de jugadores ("
              << registroJugadores.cantidadPerfiles() << " registrados)\n";
    std::cout << "2. Nueva partida de Domino (2 a 4 jugadores)\n";
    std::cout << "3. Nueva partida de Scrabble 10x10 (2 a 4 jugadores)"
              << (scrabbleDisponible ? "" : " [NO DISPONIBLE]") << "\n";
    std::cout << "4. Continuar partida guardada\n";
    std::cout << "5. Administrar partidas guardadas (ver / eliminar)\n";
    std::cout << "6. Ver estadisticas y rankings\n";
    std::cout << "7. Ver instrucciones y reglas de los juegos\n";
    std::cout << "0. Salir\n";

    int opcion = Consola::leerEnteroEnRango("\nSeleccione una opcion: ", 0, 7);

    switch (opcion) {
        case 1:
            gestionarPerfiles();
            break;
        case 2:
            iniciarNuevaPartida(TipoJuego::DOMINO);
            break;
        case 3:
            if (!scrabbleDisponible) {
                Consola::imprimirError("Scrabble no esta disponible porque falta 'datos/diccionario.txt'.");
                Consola::pausar();
            } else {
                iniciarNuevaPartida(TipoJuego::SCRABBLE);
            }
            break;
        case 4:
            cargarPartidaGuardada();
            break;
        case 5:
            eliminarPartidaGuardada();
            break;
        case 6:
            mostrarEstadisticasYRankings();
            break;
        case 7:
            mostrarInstrucciones();
            break;
        case 0:
            ejecutando = false;
            break;
    }
}

void SistemaConsola::gestionarPerfiles() {
    bool volver = false;
    while (!volver) {
        Consola::imprimirTitulo("GESTION DE PERFILES DE JUGADORES");
        std::cout << "1. Registrar nuevo jugador\n";
        std::cout << "2. Listar jugadores registrados\n";
        std::cout << "0. Volver al menu principal\n";

        int opcion = Consola::leerEnteroEnRango("\nSeleccione una opcion: ", 0, 2);
        switch (opcion) {
            case 1:
                registrarNuevoPerfil();
                break;
            case 2:
                listarPerfilesRegistrados();
                Consola::pausar();
                break;
            case 0:
                volver = true;
                break;
        }
    }
}

void SistemaConsola::registrarNuevoPerfil() {
    Consola::imprimirTitulo("REGISTRAR NUEVO PERFIL");
    std::string alias = Consola::leerAliasValido(
        "Ingrese el identificador unico (ID, 2-16 caracteres alfanumericos/_): "
    );
    std::string nombre = Consola::leerNombreValido(
        "Ingrese el nombre del jugador (2-40 caracteres): "
    );

    std::string mensajeError;
    if (!registroJugadores.registrarPerfil(alias, nombre, mensajeError)) {
        Consola::imprimirError(mensajeError);
        Consola::pausar();
        return;
    }

    servicioEstadisticas.asegurarJugador(alias);

    if (!repoJugadores.guardar(registroJugadores)) {
        Consola::imprimirError("No se pudo guardar el perfil en disco.");
    }
    if (!repoEstadisticas.guardar(servicioEstadisticas)) {
        Consola::imprimirError("No se pudieron guardar las estadisticas en disco.");
    }

    Consola::imprimirMensaje("Perfil '" + alias + "' (" + nombre + ") registrado correctamente.");
    Consola::pausar();
}

void SistemaConsola::listarPerfilesRegistrados() const {
    Consola::imprimirTitulo("JUGADORES REGISTRADOS");
    const std::vector<Perfil>& perfiles = registroJugadores.obtenerTodos();
    if (perfiles.empty()) {
        Consola::imprimirMensaje("No hay jugadores registrados todavia.");
        return;
    }

    std::cout << std::left << std::setw(6) << "No."
              << std::setw(18) << "ID (Alias)"
              << std::setw(26) << "Nombre"
              << "Fecha de registro\n";
    Consola::imprimirSeparador();

    for (size_t i = 0; i < perfiles.size(); ++i) {
        std::cout << std::left << std::setw(6) << (i + 1)
                  << std::setw(18) << perfiles[i].getAlias()
                  << std::setw(26) << perfiles[i].getNombre()
                  << perfiles[i].getFechaRegistro() << "\n";
    }
}

const Perfil* SistemaConsola::seleccionarPerfilDisponible(
    const std::vector<std::string>& yaElegidos) const {
    const std::vector<Perfil>& todos = registroJugadores.obtenerTodos();
    std::vector<const Perfil*> disponibles;

    for (size_t i = 0; i < todos.size(); ++i) {
        bool usado = false;
        std::string aliasMayus = Consola::aMayusculas(todos[i].getAlias());
        for (size_t j = 0; j < yaElegidos.size(); ++j) {
            if (Consola::aMayusculas(yaElegidos[j]) == aliasMayus) {
                usado = true;
                break;
            }
        }
        if (!usado) {
            disponibles.push_back(&todos[i]);
        }
    }

    if (disponibles.empty()) {
        return nullptr;
    }

    std::cout << "\nPerfiles disponibles:\n";
    for (size_t i = 0; i < disponibles.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << disponibles[i]->getNombre() << "\n";
    }

    int sel = Consola::leerEnteroEnRango(
        "Seleccione el numero de perfil: ",
        1,
        static_cast<int>(disponibles.size())
    );
    return disponibles[static_cast<size_t>(sel - 1)];
}

void SistemaConsola::liberarParticipantes(std::vector<Jugador*>& participantes) {
    for (size_t i = 0; i < participantes.size(); ++i) {
        delete participantes[i];
    }
    participantes.clear();
}

std::vector<Jugador*> SistemaConsola::configurarParticipantes(TipoJuego tipo) {
    std::vector<Jugador*> participantes;
    std::string nombreJuego = (tipo == TipoJuego::DOMINO) ? "DOMINO" : "SCRABBLE 10x10";
    Consola::imprimirTitulo("CONFIGURAR PARTIDA DE " + nombreJuego);

    int totalJugadores = Consola::leerEnteroEnRango(
        "Numero total de jugadores (2 a 4): ", 2, 4
    );

    int maxHumanosPosibles = registroJugadores.cantidadPerfiles();
    if (maxHumanosPosibles > totalJugadores) {
        maxHumanosPosibles = totalJugadores;
    }

    if (maxHumanosPosibles == 0) {
        Consola::imprimirMensaje(
            "No hay perfiles humanos registrados. Se jugara una partida entre bots."
        );
    }

    int numHumanos = 0;
    if (maxHumanosPosibles > 0) {
        std::ostringstream oss;
        oss << "Cuantos jugadores humanos participaran? (0 a " << maxHumanosPosibles << "): ";
        numHumanos = Consola::leerEnteroEnRango(oss.str(), 0, maxHumanosPosibles);
    }

    std::vector<std::string> aliasElegidos;
    for (int i = 0; i < numHumanos; ++i) {
        std::cout << "\n--- Seleccionando Jugador Humano #" << (i + 1) << " ---";
        const Perfil* perfil = seleccionarPerfilDisponible(aliasElegidos);
        if (perfil == nullptr) {
            Consola::imprimirError("No hay mas perfiles humanos disponibles.");
            liberarParticipantes(participantes);
            return participantes;
        }
        aliasElegidos.push_back(perfil->getAlias());
        participantes.push_back(new JugadorHumano(perfil));
    }

    int numBots = totalJugadores - numHumanos;
    int candidatoBot = 1;
    for (int i = 0; i < numBots; ++i) {
        std::string aliasBot;
        bool colision = true;
        while (colision) {
            std::ostringstream oss;
            oss << "Bot_" << candidatoBot++;
            aliasBot = oss.str();
            colision = registroJugadores.existeAlias(aliasBot);
            for (size_t k = 0; k < aliasElegidos.size(); ++k)
                if (Consola::aMayusculas(aliasElegidos[k]) == Consola::aMayusculas(aliasBot)) colision = true;
        }
        participantes.push_back(new JugadorBot(aliasBot));
    }

    return participantes;
}

void SistemaConsola::iniciarNuevaPartida(TipoJuego tipo) {
    liberarPartidaActual();

    std::vector<Jugador*> participantes = configurarParticipantes(tipo);
    if (participantes.size() < 2) {
        liberarParticipantes(participantes);
        Consola::pausar();
        return;
    }

    partidaActual = FabricaJuegos::crearJuego(tipo, &diccionarioScrabble);
    if (partidaActual == nullptr) {
        Consola::imprimirError("No se pudo instanciar el juego seleccionado.");
        liberarParticipantes(participantes);
        Consola::pausar();
        return;
    }

    if (!partidaActual->iniciarNuevaPartida(participantes)) {
        Consola::imprimirError("Error al inicializar la partida.");
        // Si el motor ya incorporo los punteros, el juego es su propietario.
        if (partidaActual->getJugadores().empty()) liberarParticipantes(participantes);
        liberarPartidaActual();
        Consola::pausar();
        return;
    }

    ranuraActiva = 0;
    nombrePartidaActiva.clear();
    ejecutarBuclePartida();
}

void SistemaConsola::ejecutarBuclePartida() {
    if (partidaActual == nullptr) {
        return;
    }

    while (partidaActual != nullptr &&
           partidaActual->getEstado() == EstadoPartida::EN_CURSO) {
        const std::vector<Jugador*>& jugadores = partidaActual->getJugadores();
        int idxActual = partidaActual->getIndiceTurnoActual();
        Jugador* jugadorTurno = jugadores[static_cast<size_t>(idxActual)];

        // Limpiar vista anterior y pedir confirmacion antes de revelar mano privada
        Consola::limpiarPantalla();
        if (!jugadorTurno->esBot()) {
            Consola::imprimirTitulo("CONFIRMACION DE CAMBIO DE TURNO");
            std::cout << "Siguiente turno: " << jugadorTurno->getNombreVisible() << "\n";
            std::cout << "Asegurese de que los demas participantes no miren su mano.\n";
            Consola::pausar();
            Consola::limpiarPantalla();
        }

        partidaActual->mostrarEstado();

        bool continuar = partidaActual->ejecutarTurno();
        if (!continuar) {
            if (partidaActual->getEstado() == EstadoPartida::PAUSADA) {
                std::cout << "\n1. Guardar partida y volver al menu principal\n";
                std::cout << "2. Salir al menu principal sin guardar\n";
                std::cout << "3. Ver instrucciones y reglas\n";
                std::cout << "4. Reanudar partida\n";
                int op = Consola::leerEnteroEnRango("Seleccione una opcion: ", 1, 4);
                if (op == 1) {
                    guardarPartidaEnRanura();
                    liberarPartidaActual();
                    return;
                } else if (op == 2) {
                    liberarPartidaActual();
                    return;
                } else if (op == 3) {
                    mostrarInstrucciones();
                    partidaActual->reanudarPartida();
                } else {
                    partidaActual->reanudarPartida();
                }
            }
        }
    }

    if (partidaActual != nullptr &&
        partidaActual->getEstado() == EstadoPartida::FINALIZADA) {
        Consola::limpiarPantalla();
        partidaActual->mostrarEstado();
        ResultadoPartida resultado = partidaActual->obtenerResultado();

        Consola::imprimirTitulo("PARTIDA FINALIZADA");
        Consola::imprimirMensaje("Motivo: " + resultado.motivoFin);
        Consola::imprimirSeparador();

        for (size_t i = 0; i < resultado.resultados.size(); ++i) {
            const ResultadoJugador& r = resultado.resultados[i];
            std::string etiqueta = "          ";
            if (r.ganador) {
                etiqueta = "[GANADOR] ";
            } else if (r.empatado) {
                etiqueta = "[EMPATE]  ";
            }

            const Perfil* perfilResultado = registroJugadores.obtenerPerfil(r.alias);
            std::string nombreResultado = r.alias;
            if (r.tipo == TipoJugador::HUMANO && perfilResultado != nullptr) {
                nombreResultado = perfilResultado->getNombre();
            } else if (r.tipo == TipoJugador::BOT) {
                nombreResultado = (r.alias.size() > 4 && r.alias.compare(0, 4, "Bot_") == 0)
                                      ? "Oponente automatico " + r.alias.substr(4)
                                      : "Oponente automatico";
            }
            if (resultado.tipoJuego == TipoJuego::SCRABBLE) {
                std::cout << etiqueta
                          << std::left << std::setw(28) << nombreResultado
                          << "Obtenidos: " << std::setw(5) << r.puntosObtenidos
                          << "Descuento: -" << std::setw(4) << r.puntosDescontados
                          << "Final: " << r.puntaje << "\n";
            } else {
                std::cout << etiqueta
                          << std::left << std::setw(28) << nombreResultado
                          << "Puntaje: " << r.puntaje << "\n";
            }
        }

        servicioEstadisticas.registrarResultadoPartida(resultado);
        if (!repoEstadisticas.guardar(servicioEstadisticas)) {
            Consola::imprimirError("No se pudieron guardar las estadisticas actualizadas.");
        }

        if (ranuraActiva > 0) {
            repoPartidas.eliminarRanura(ranuraActiva);
            std::ostringstream oss;
            oss << "Ranura #" << ranuraActiva
                << " liberada automaticamente al finalizar la partida.";
            Consola::imprimirMensaje(oss.str());
        }

        liberarPartidaActual();
        Consola::pausar();
    }
}

void SistemaConsola::mostrarRanurasGuardadas() const {
    std::vector<InfoRanura> ranuras = repoPartidas.listarRanuras();
    Consola::imprimirSeparador();
    for (size_t i = 0; i < ranuras.size(); ++i) {
        const InfoRanura& info = ranuras[i];
        std::cout << "Ranura " << info.ranura << ": ";
        if (!info.ocupada) {
            std::cout << "[VACIA]\n";
        } else {
            std::string nombreJuego = (info.tipoJuego == TipoJuego::DOMINO)
                                          ? "Domino"
                                          : "Scrabble 10x10";
            std::cout << "\"" << info.nombrePartida << "\" (" << nombreJuego << ")\n";
            std::string turnoVisible = info.turnoPendiente;
            const Perfil* perfilTurno = registroJugadores.obtenerPerfil(info.turnoPendiente);
            if (perfilTurno != nullptr) turnoVisible = perfilTurno->getNombre();
            else if (info.turnoPendiente.find("Bot_") == 0) turnoVisible = "Oponente automatico " + info.turnoPendiente.substr(4);
            std::cout << "          Fecha: " << info.fechaGuardado
                      << " | Turno pendiente: " << turnoVisible << "\n";
            std::cout << "          Jugadores (" << info.numeroJugadores << "): ";
            for (size_t j = 0; j < info.participantes.size(); ++j) {
                if (j > 0) std::cout << ", ";
                const std::string& participante = info.participantes[j];
                size_t marca = participante.find(" (");
                std::string alias = marca == std::string::npos ? participante : participante.substr(0, marca);
                const Perfil* perfil = registroJugadores.obtenerPerfil(alias);
                if (perfil != nullptr) std::cout << perfil->getNombre();
                else if (alias.find("Bot_") == 0) std::cout << "Oponente automatico " << alias.substr(4);
                else std::cout << alias;
            }
            std::cout << "\n";
        }
    }
    Consola::imprimirSeparador();
}

void SistemaConsola::guardarPartidaEnRanura() {
    if (partidaActual == nullptr) {
        return;
    }

    Consola::imprimirTitulo("GUARDAR PARTIDA");
    mostrarRanurasGuardadas();

    int ranura = ranuraActiva;
    if (ranura > 0) {
        std::ostringstream oss;
        oss << "Esta partida pertenece a la Ranura #" << ranura
            << " (\"" << nombrePartidaActiva << "\"). Actualizar esa misma ranura?";
        if (!Consola::leerConfirmacion(oss.str())) {
            ranura = Consola::leerEnteroEnRango(
                "Seleccione ranura de guardado (1 a 3, 0 para cancelar): ", 0, 3
            );
            if (ranura == 0) {
                return;
            }
        }
    } else {
        ranura = Consola::leerEnteroEnRango(
            "Seleccione ranura de guardado (1 a 3, 0 para cancelar): ", 0, 3
        );
        if (ranura == 0) {
            return;
        }
    }

    if (ranura != ranuraActiva && repoPartidas.estaRanuraOcupada(ranura)) {
        if (!Consola::leerConfirmacion("La ranura ya contiene una partida. Desea reemplazarla?")) {
            return;
        }
    }

    std::string nombreGuardar = nombrePartidaActiva;
    if (nombreGuardar.empty() || ranura != ranuraActiva) {
        nombreGuardar = Consola::leerNombreValido(
            "Ingrese un nombre reconocible para esta partida: "
        );
    }

    std::string fecha = Consola::obtenerFechaHoraActual();
    if (repoPartidas.guardarPartida(ranura, nombreGuardar, *partidaActual, fecha)) {
        ranuraActiva = ranura;
        nombrePartidaActiva = nombreGuardar;
        Consola::imprimirMensaje("Partida '" + nombreGuardar + "' guardada exitosamente.");
    } else {
        Consola::imprimirError("No se pudo guardar la partida en disco.");
    }
    Consola::pausar();
}

void SistemaConsola::cargarPartidaGuardada() {
    Consola::imprimirTitulo("CONTINUAR PARTIDA GUARDADA");
    mostrarRanurasGuardadas();

    int ranura = Consola::leerEnteroEnRango(
        "Seleccione la ranura a cargar (1 a 3, 0 para volver): ", 0, 3
    );
    if (ranura == 0) {
        return;
    }

    if (!repoPartidas.estaRanuraOcupada(ranura)) {
        Consola::imprimirError("La ranura seleccionada esta vacia.");
        Consola::pausar();
        return;
    }

    liberarPartidaActual();

    std::string mensajeError;
    std::string nombreCargado;
    Juego* juegoCargado = repoPartidas.cargarPartida(
        ranura,
        registroJugadores,
        &diccionarioScrabble,
        nombreCargado,
        mensajeError
    );

    if (juegoCargado == nullptr) {
        Consola::imprimirError("No se pudo cargar la partida: " + mensajeError);
        Consola::pausar();
        return;
    }

    partidaActual = juegoCargado;
    ranuraActiva = ranura;
    nombrePartidaActiva = nombreCargado;
    Consola::imprimirMensaje("Partida '" + nombrePartidaActiva + "' cargada correctamente.");
    Consola::pausar();
    ejecutarBuclePartida();
}

void SistemaConsola::eliminarPartidaGuardada() {
    Consola::imprimirTitulo("ADMINISTRAR PARTIDAS GUARDADAS");
    mostrarRanurasGuardadas();

    int ranura = Consola::leerEnteroEnRango(
        "Seleccione la ranura a eliminar (1 a 3, 0 para volver): ", 0, 3
    );
    if (ranura == 0) {
        return;
    }

    if (!repoPartidas.estaRanuraOcupada(ranura)) {
        Consola::imprimirError("La ranura ya se encuentra vacia.");
        Consola::pausar();
        return;
    }

    if (Consola::leerConfirmacion("Seguro que desea eliminar permanentemente esta partida?")) {
        if (repoPartidas.eliminarRanura(ranura)) {
            Consola::imprimirMensaje("Ranura eliminada correctamente.");
        } else {
            Consola::imprimirError("No se pudo eliminar el archivo de la ranura.");
        }
    }
    Consola::pausar();
}

void SistemaConsola::mostrarEstadisticasYRankings() const {
    Consola::imprimirTitulo("ESTADISTICAS Y RANKINGS DE JUGADORES");
    std::cout << "Total global de partidas terminadas de Domino  : "
              << servicioEstadisticas.getTotalPartidasTerminadasDomino() << "\n";
    std::cout << "Total global de partidas terminadas de Scrabble: "
              << servicioEstadisticas.getTotalPartidasTerminadasScrabble() << "\n";

    std::vector<EstadisticaJugador> rankDomino = servicioEstadisticas.obtenerRankingDomino();
    std::cout << "\n--- RANKING DOMINO ---\n";
    if (rankDomino.empty()) {
        std::cout << "Sin registros disponibles.\n";
    } else {
        std::cout << std::left << std::setw(5) << "Pos"
                  << std::setw(26) << "Jugador"
                  << std::setw(9) << "Jugadas"
                  << std::setw(9) << "Ganadas"
                  << std::setw(10) << "Empates"
                  << std::setw(10) << "Derrotas"
                  << "Puntos\n";
        Consola::imprimirSeparador();
        for (size_t i = 0; i < rankDomino.size(); ++i) {
            const EstadisticaJugador& e = rankDomino[i];
            std::cout << std::left << std::setw(5) << (i + 1)
                      << std::setw(26) << (registroJugadores.obtenerPerfil(e.alias) ? registroJugadores.obtenerPerfil(e.alias)->getNombre() : e.alias)
                      << std::setw(9) << e.partidasJugadasDomino
                      << std::setw(9) << e.partidasGanadasDomino
                      << std::setw(10) << e.partidasEmpatadasDomino
                      << std::setw(10) << e.partidasPerdidasDomino
                      << e.puntosAcumuladosDomino << "\n";
        }
    }

    std::vector<EstadisticaJugador> rankScrabble = servicioEstadisticas.obtenerRankingScrabble();
    std::cout << "\n--- RANKING SCRABBLE 10x10 ---\n";
    if (rankScrabble.empty()) {
        std::cout << "Sin registros disponibles.\n";
    } else {
        std::cout << std::left << std::setw(5) << "Pos"
                  << std::setw(26) << "Jugador"
                  << std::setw(9) << "Jugadas"
                  << std::setw(9) << "Ganadas"
                  << std::setw(10) << "Empates"
                  << std::setw(10) << "Derrotas"
                  << "Puntos\n";
        Consola::imprimirSeparador();
        for (size_t i = 0; i < rankScrabble.size(); ++i) {
            const EstadisticaJugador& e = rankScrabble[i];
            std::cout << std::left << std::setw(5) << (i + 1)
                      << std::setw(26) << (registroJugadores.obtenerPerfil(e.alias) ? registroJugadores.obtenerPerfil(e.alias)->getNombre() : e.alias)
                      << std::setw(9) << e.partidasJugadasScrabble
                      << std::setw(9) << e.partidasGanadasScrabble
                      << std::setw(10) << e.partidasEmpatadasScrabble
                      << std::setw(10) << e.partidasPerdidasScrabble
                      << e.puntosAcumuladosScrabble << "\n";
        }
    }

    Consola::pausar();
}

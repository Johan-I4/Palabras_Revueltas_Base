#include "Juego.h"
#include <iostream>

using namespace std;

Juego::Juego() {
    catalogo.cargarPalabrasIniciales();
}

Juego::~Juego() {}

Jugador Juego::getJugador() {
    return jugador;
}

Tablero Juego::getTablero() {
    return tablero;
}

Catalogo Juego::getCatalogo() {
    return catalogo;
}

int Juego::getPalabrasPorPartida() {
    return PALABRAS_POR_PARTIDA;
}

void Juego::ejecutar() {
    int opcion = 0;
    do {
        opcion = mostrarMenu();
        switch (opcion) {
            case 1:
                solicitarNombre();
                iniciarPartida();
                break;
            case 2:
                cout << "Saliendo del juego..." << endl;
                break;
            default:
                cout << "Opcion invalida. Intenta de nuevo." << endl;
                break;
        }
    } while (opcion != 2);
}

int Juego::mostrarMenu() {
    int opcion = 0;
    cout << "\n=== MENU PRINCIPAL ===" << endl;
    cout << "1. Iniciar partida" << endl;
    cout << "2. Salir" << endl;
    cout << "Selecciona una opcion: ";
    cin >> opcion;
    cin.ignore(); // Limpiar buffer para futuras lecturas con getline
    return opcion;
}

void Juego::solicitarNombre() {
    string nombre;
    do {
        nombre = jugador.escribirNombre();
        if (!jugador.setNombreUsuario(nombre)) {
            cout << "Nombre no valido. Por favor intenta de nuevo." << endl;
        }
    } while (jugador.getNombreUsuario().empty());
}

void Juego::iniciarPartida() {
    jugador.reiniciarPartida();
    tablero.reiniciar();
    catalogo.reiniciar();

    cout << "\n¡Bienvenido, " << jugador.getNombreUsuario() << "! Comienza la partida." << endl;

    while (!verificarFinPartida()) {
        Palabra palabraActual = catalogo.obtenerSiguientePalabra();
        jugarPalabra(palabraActual);
    }

    mostrarMarcadorFinal();
}

void Juego::jugarPalabra(Palabra palabra) {
    tablero.reiniciar();
    tablero.cargarPalabra(palabra);
    tablero.mostrar();

    string respuesta = jugador.escribirRespuesta();
    tablero.colocarRespuesta(respuesta);

    bool acierto = comprobarRespuesta(palabra, respuesta);
    registrarResultado(acierto);
    mostrarAciertos();
}

bool Juego::comprobarRespuesta(Palabra palabra, string respuesta) {
    return palabra.comprobar(respuesta);
}

void Juego::registrarResultado(bool acierto) {
    if (acierto) {
        cout << "¡Correcto!" << endl;
        jugador.registrarAcierto();
    } else {
        cout << "Incorrecto." << endl;
    }
}

void Juego::mostrarAciertos() {
    cout << "Aciertos actuales: " << jugador.getPalabrasAcertadas()
         << " / " << PALABRAS_POR_PARTIDA << endl;
}

bool Juego::verificarFinPartida() {
    return !catalogo.hayMasPalabras() || catalogo.getIndiceActual() >= PALABRAS_POR_PARTIDA;
}

void Juego::mostrarMarcadorFinal() {
    cout << "\n=== FIN DE LA PARTIDA ===" << endl;
    cout << "Jugador: " << jugador.getNombreUsuario() << endl;
    cout << "Puntuacion final: " << jugador.getPalabrasAcertadas()
         << " de " << PALABRAS_POR_PARTIDA << endl;
}

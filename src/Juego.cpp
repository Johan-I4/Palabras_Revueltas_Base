#include "Juego.h"
#include <iostream>

// Constructor
Juego::Juego() {
    // Inicialización de atributos si es necesario
}

// Destructor
Juego::~Juego() {
    // Liberación de recursos si es necesario
}

// Getters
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

// Métodos de lógica del juego
void Juego::ejecutar() {
    // Implementación del ciclo principal del programa
}

int Juego::mostrarMenu() {
    int opcion = 0;
    // Lógica para mostrar opciones y leer la selección
    return opcion;
}

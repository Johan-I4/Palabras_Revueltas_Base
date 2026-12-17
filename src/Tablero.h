#ifndef TABLERO_H
#define TABLERO_H

#include <string>
#include <vector>
#include "Celda.h"
#include "Palabra.h"

/**
 * Pantalla de juego: guarda la palabra actual y una Celda por cada letra
 * de esa palabra. Muestra el ejercicio y recibe la respuesta del jugador.
 */
class Tablero {
private:
    std::vector<Celda> celdas;
    Palabra palabraActual;

public:
    Tablero();
    ~Tablero();

    std::vector<Celda> getCeldas();
    void setCeldas(std::vector<Celda> celdas);
    Palabra getPalabraActual();
    void setPalabraActual(Palabra palabra);

    // Métodos de funcionalidad
    void cargarPalabra(Palabra palabra);
    void mostrar();
    bool colocarLetra(int posicion, std::string letra);
    void colocarRespuesta(std::string respuesta);
    std::string obtenerRespuesta();
    void reiniciar();
};

#endif // TABLERO_H

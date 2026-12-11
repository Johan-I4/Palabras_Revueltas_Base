#ifndef CATALOGO_H
#define CATALOGO_H
#include <vector>
#include <string>
#include "Palabra.h"
#include "Enums.h"

class Catalogo
{
private:
    std::vector<Palabra> palabras;
    std::vector<Palabra> palabrasPartida;
    int indiceActual;

public:
    Catalogo();
    ~Catalogo();

    std::vector<Palabra> getPalabras();
    void setPalabras(std::vector<Palabra> palabras);
    std::vector<Palabra> getPalabrasPartida();
    int getIndiceActual();

    void cargarPalabrasIniciales();
    bool agregarPalabra(Palabra palabra);
    bool validarPalabra(Palabra palabra);
    Palabra obtenerSiguientePalabra();
    bool hayMasPalabras();
    void reiniciar();
};

#endif // CATALOGO_H

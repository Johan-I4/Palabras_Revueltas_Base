#ifndef CELDA_H
#define CELDA_H

#include <string>

/**
 * Una posición (una letra) de la palabra que se muestra en el Tablero.
 * Guarda la letra que el jugador ha ingresado y si esa letra es una pista
 * proporcionada por el juego (las pistas no se pueden modificar).
 */
class Celda {
private:
    std::string letraIngresada;   // string y no char: las letras con acento o ñ ocupan 2 bytes en UTF-8
    bool letraProporcionada;      // true = la celda es una pista

public:
    Celda();
    Celda(std::string letra, bool letraProporcionada);
    ~Celda();

    std::string getLetraIngresada() const;
    void setLetraIngresada(std::string letra);
    bool getLetraProporcionada() const;
    void setLetraProporcionada(bool letraProporcionada);

    // Métodos de funcionalidad
    bool guardarLetra(std::string letra);
    void definirLetraProporcionada(std::string letra);
    void restablecer();
};

#endif // CELDA_H

#include "Celda.h"

// Constructor por defecto: celda vacía y que no es pista.
Celda::Celda() : letraIngresada(""), letraProporcionada(false) {}

// Constructor con parámetros.
Celda::Celda(std::string letra, bool letraProporcionada)
    : letraIngresada(letra), letraProporcionada(letraProporcionada) {}

// Destructor vacío: no hay memoria dinámica que liberar (std::string se libera solo).
Celda::~Celda() {}

std::string Celda::getLetraIngresada() const { return letraIngresada; }

void Celda::setLetraIngresada(std::string letra) { letraIngresada = letra; }

bool Celda::getLetraProporcionada() const { return letraProporcionada; }

void Celda::setLetraProporcionada(bool letraProporcionada) {
    this->letraProporcionada = letraProporcionada;
}

// ---------------- Métodos de funcionalidad ----------------

// Guarda la letra del jugador. Devuelve false (y no cambia nada) si la celda
// es una pista o si el texto no es exactamente UNA letra.
bool Celda::guardarLetra(std::string letra) {
    if (letraProporcionada) {
        return false;
    }

    // Contar letras en UTF-8: los bytes de continuación empiezan con los bits 10,
    // así que solo se cuentan los bytes que NO son de continuación.
    int cantidadLetras = 0;
    for (unsigned char byte : letra) {
        if ((byte & 0xC0) != 0x80) {
            ++cantidadLetras;
        }
    }
    if (cantidadLetras != 1) {
        return false;
    }

    letraIngresada = letra;
    return true;
}

// Deja la celda como pista con esta letra (acepta acentos y ñ).
// Si el texto no es exactamente una letra, la celda no cambia.
void Celda::definirLetraProporcionada(std::string letra) {
    // Se reutiliza la validación de guardarLetra con una celda temporal
    // (una celda nueva no es pista, así que guardarLetra sí la evalúa).
    Celda validadora;
    if (validadora.guardarLetra(letra)) {
        letraIngresada = letra;
        letraProporcionada = true;
    }
}

// Borra lo que escribió el jugador, pero conserva las pistas.
void Celda::restablecer() {
    if (!letraProporcionada) {
        letraIngresada.clear();
    }
}

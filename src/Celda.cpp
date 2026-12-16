#include "Celda.h"

Celda::Celda()
    : letraIngresada(""), letraProporcionada(false) {}

Celda::Celda(std::string letra, bool letraProporcionada)
    : letraIngresada(letra), letraProporcionada(letraProporcionada) {}

Celda::~Celda() {}

std::string Celda::getLetraIngresada() const {
    return letraIngresada;
}

void Celda::setLetraIngresada(std::string letra) {
    letraIngresada = letra;
}

bool Celda::getLetraProporcionada() const {
    return letraProporcionada;
}

void Celda::setLetraProporcionada(bool letraProporcionada) {
    this->letraProporcionada = letraProporcionada;
}

bool Celda::guardarLetra(std::string letra) {

    if (letraProporcionada) {
        return false;
    }

    letraIngresada = letra;
    return true;
}

void definirLetraProporcionadaAux() {}

void Celda::definirLetraProporcionada(std::string letra) {
    letraIngresada = letra;
    letraProporcionada = true;
}

void Celda::restablecer() {
    letraIngresada = "";
    letraProporcionada = false;
}
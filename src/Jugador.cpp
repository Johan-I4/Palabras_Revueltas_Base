#include "Jugador.h"
#include <iostream>

using namespace std;

Jugador::Jugador() {
    nombreUsuario = "Invitado";
    palabrasAcertadas = 0;
}

Jugador::Jugador(string nombreUsuario) {
    this->nombreUsuario = nombreUsuario;
    palabrasAcertadas = 0;
}

Jugador::~Jugador() {
}

string Jugador::getNombreUsuario() {
    return nombreUsuario;
}

bool Jugador::setNombreUsuario(string nombreUsuario) {
    if (nombreUsuario.empty()) {
        return false;
    }
    this->nombreUsuario = nombreUsuario;
    return true;
}

int Jugador::getPalabrasAcertadas() {
    return palabrasAcertadas;
}

void Jugador::setPalabrasAcertadas(int palabrasAcertadas) {
    if (palabrasAcertadas >= 0) {
        this->palabrasAcertadas = palabrasAcertadas;
    }
}

string Jugador::escribirNombre() {
    string entrada;
    getline(cin >> ws, entrada);
    return entrada;
}

string Jugador::escribirRespuesta() {
    string respuesta;
    getline(cin >> ws, respuesta);
    return respuesta;
}

void Jugador::registrarAcierto() {
    palabrasAcertadas++;
}

void Jugador::reiniciarPartida() {
    palabrasAcertadas = 0;
}

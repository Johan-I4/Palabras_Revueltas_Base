#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>

using namespace std;

class Jugador {
private:
    string nombreUsuario;
    int palabrasAcertadas;

public:
    Jugador();
    Jugador(string nombreUsuario);
    ~Jugador();

    string getNombreUsuario();
    bool setNombreUsuario(string nombreUsuario);

    int getPalabrasAcertadas();
    void setPalabrasAcertadas(int palabrasAcertadas);

    string escribirNombre();
    string escribirRespuesta();

    void registrarAcierto();
    void reiniciarPartida();
};

#endif

#ifndef JUEGO_H
#define JUEGO_H
#include <string>
#include "Jugador.h"
#include "Tablero.h"
#include "Catalogo.h"
#include "Palabra.h"
#include "Mapadeusuario.h"


class Juego {
private:
    static const int PALABRAS_POR_PARTIDA = 5; // El subrayado en UML indica atributo static (constante por estar en mayúsculas)
    Jugador jugador;
    Tablero tablero;
    Catalogo catalogo;
    Mapadeusuario registroUsuarios;


    void jugarPalabra(Palabra palabra);

public:
    Juego();
    ~Juego();

    Jugador getJugador();
    Tablero getTablero();
    Catalogo getCatalogo();
    static int getPalabrasPorPartida(); // El subrayado en UML indica método static

    void ejecutar();
    int mostrarMenu();
    void solicitarNombre();
    void iniciarPartida();
    bool comprobarRespuesta(Palabra palabra, std::string respuesta);
    void registrarResultado(bool acierto);
    void mostrarAciertos();
    bool verificarFinPartida();
    void mostrarMarcadorFinal();
};

#endif // JUEGO_H

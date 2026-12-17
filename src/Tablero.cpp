#include "Tablero.h"
#include <iostream>

// Constructor: tablero vacío. Se inicializa palabraActual explícitamente
// para no depender de que Palabra tenga constructor sin argumentos.
Tablero::Tablero() : palabraActual("") {}

// Destructor vacío: los vector y los objetos se liberan solos.
Tablero::~Tablero() {}

std::vector<Celda> Tablero::getCeldas() { return celdas; }

void Tablero::setCeldas(std::vector<Celda> celdas) { this->celdas = celdas; }

Palabra Tablero::getPalabraActual() { return palabraActual; }

void Tablero::setPalabraActual(Palabra palabra) { palabraActual = palabra; }

// ---------------- Métodos de funcionalidad ----------------

// Prepara el tablero para una palabra: una celda por cada LETRA (no por cada byte,
// por eso se usa separarLetras). En una palabra INCOMPLETA, las letras que Palabra
// dejó visibles (todas las que no son "_") quedan como pistas.
void Tablero::cargarPalabra(Palabra palabra) {
    palabraActual = palabra;
    celdas.clear();

    std::vector<std::string> letrasOriginal = Palabra::separarLetras(palabra.getTextoOriginal());
    std::vector<std::string> letrasRevuelto = Palabra::separarLetras(palabra.getTextoRevuelto());

    for (size_t i = 0; i < letrasOriginal.size(); i++) {
        Celda celda;

        bool esPista = palabra.getTipo() == TipoEjercicio::INCOMPLETA
                       && i < letrasRevuelto.size()
                       && letrasRevuelto[i] != "_";
        if (esPista) {
            celda.definirLetraProporcionada(letrasOriginal[i]);
        }

        celdas.push_back(celda);
    }
}

// Imprime la instrucción según el tipo de ejercicio y una fila con las celdas
// (la letra de la celda o "_" si está vacía).
void Tablero::mostrar() {
    if (celdas.empty()) {
        std::cout << "\n(No hay una palabra cargada en el tablero)" << std::endl;
        return;
    }

    std::cout << std::endl;
    switch (palabraActual.getTipo()) {
        case TipoEjercicio::INCOMPLETA:
            std::cout << "Completa la palabra:" << std::endl;
            break;
        case TipoEjercicio::SIN_ACENTOS:
            std::cout << "Escribe la palabra con sus acentos: "
                      << palabraActual.getTextoRevuelto() << std::endl;
            break;
        case TipoEjercicio::DESORDENADA: {
            std::cout << "Ordena las letras:";
            std::vector<std::string> letras = Palabra::separarLetras(palabraActual.getTextoRevuelto());
            for (const std::string& letra : letras) {
                std::cout << " " << letra;
            }
            std::cout << std::endl;
            break;
        }
    }

    for (const Celda& celda : celdas) {
        if (celda.getLetraIngresada().empty()) {
            std::cout << "_ ";
        } else {
            std::cout << celda.getLetraIngresada() << " ";
        }
    }
    std::cout << std::endl;
}

// Coloca UNA letra en una posición. Devuelve false si la posición no existe
// o si la celda no la acepta (es pista o no es exactamente una letra).
bool Tablero::colocarLetra(int posicion, std::string letra) {
    if (posicion < 0 || posicion >= static_cast<int>(celdas.size())) {
        return false;
    }
    return celdas[posicion].guardarLetra(letra);
}

// Reparte la respuesta del jugador letra por letra, desde la primera celda.
// Primero se borra lo anterior (restablecer conserva las pistas); las pistas
// rechazan cualquier cambio y las letras que sobren se ignoran.
void Tablero::colocarRespuesta(std::string respuesta) {
    std::vector<std::string> letras = Palabra::separarLetras(respuesta);

    for (size_t i = 0; i < celdas.size(); i++) {
        celdas[i].restablecer();
        if (i < letras.size()) {
            celdas[i].guardarLetra(letras[i]);
        }
    }
}

// Junta las letras de todas las celdas en un solo texto.
std::string Tablero::obtenerRespuesta() {
    std::string respuesta;
    for (const Celda& celda : celdas) {
        respuesta += celda.getLetraIngresada();
    }
    return respuesta;
}

// Deja el tablero como recién creado: sin celdas y sin palabra.
void Tablero::reiniciar() {
    celdas.clear();
    palabraActual = Palabra("");
}

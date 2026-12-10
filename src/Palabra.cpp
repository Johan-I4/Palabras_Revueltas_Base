#include "Palabra.h"
#include <cstdlib>
#include <time.h>
#include <cctype>

using namespace std;

string convertirAMinusculas(string texto) {
    for (size_t i = 0; i < texto.length(); i++) {
        texto[i] = tolower(static_cast<unsigned char>(texto[i]));
    }
    return texto;
}

Palabra::Palabra(string textoOriginal) {
    this->textoOriginal = textoOriginal;
    this->textoRevuelto = textoOriginal;
    this->tipo = TipoEjercicio::DESORDENADA;
}

Palabra::~Palabra() {}

string Palabra::getTextoOriginal() {
    return this->textoOriginal;
}

string Palabra::getTextoRevuelto() {
    return this->textoRevuelto;
}

void Palabra::setTextoRevuelto(string textoRevuelto) {
    this->textoRevuelto = textoRevuelto;
}

TipoEjercicio Palabra::getTipo() {
    return this->tipo;
}

void Palabra::setTipo(TipoEjercicio tipo) {
    this->tipo = tipo;
}

vector<string> Palabra::separarLetras(string texto) {
    vector<string> letras;
    for (size_t i = 0; i < texto.length(); ) {
        unsigned char c = texto[i];
        int longitudChar = 1;

        if ((c & 0xE0) == 0xC0) {
            longitudChar = 2;
        } else if ((c & 0xF0) == 0xE0) {
            longitudChar = 3;
        } else if ((c & 0xF8) == 0xF0) {
            longitudChar = 4;
        }

        letras.push_back(texto.substr(i, longitudChar));
        i += longitudChar;
    }
    return letras;
}

bool Palabra::contieneAcentos() {
    vector<string> acentos = {"á", "é", "í", "ó", "ú", "Á", "É", "Í", "Ó", "Ú", "ü", "Ü"};
    for (size_t i = 0; i < acentos.size(); i++) {
        if (this->textoOriginal.find(acentos[i]) != string::npos) {
            return true;
        }
    }
    return false;
}

void Palabra::generarEjercicio(TipoEjercicio tipo) {
    this->tipo = tipo;
    vector<string> letras = separarLetras(this->textoOriginal);
    this->textoRevuelto = "";

    if (letras.empty()) return;

    switch (tipo) {
        case TipoEjercicio::INCOMPLETA: {
            for (size_t i = 0; i < letras.size(); i++) {
                if (i > 0 && i % 2 != 0) {
                    this->textoRevuelto += "_";
                } else {
                    this->textoRevuelto += letras[i];
                }
            }
            break;
        }

        case TipoEjercicio::SIN_ACENTOS: {
            for (size_t i = 0; i < letras.size(); i++) {
                if (letras[i] == "á" || letras[i] == "Á") letras[i] = "a";
                else if (letras[i] == "é" || letras[i] == "É") letras[i] = "e";
                else if (letras[i] == "í" || letras[i] == "Í") letras[i] = "i";
                else if (letras[i] == "ó" || letras[i] == "Ó") letras[i] = "o";
                else if (letras[i] == "ú" || letras[i] == "Ú" || letras[i] == "ü" || letras[i] == "Ü") letras[i] = "u";

                this->textoRevuelto += letras[i];
            }
            break;
        }

        case TipoEjercicio::DESORDENADA: {
            static bool Iniciado = false;
            if (!Iniciado) {
                srand(time(NULL));
                Iniciado = true;
            }

            if (letras.size() > 1) {
                do {
                    for (size_t i = letras.size() - 1; i > 0; i--) {
                        size_t j = rand() % (i + 1);
                        string temp = letras[i];
                        letras[i] = letras[j];
                        letras[j] = temp;
                    }

                    this->textoRevuelto = "";
                    for (size_t i = 0; i < letras.size(); i++) {
                        this->textoRevuelto += letras[i];
                    }
                } while (this->textoRevuelto == this->textoOriginal);
            } else {
                this->textoRevuelto = this->textoOriginal;
            }
            break;
        }
    }
}

bool Palabra::comprobar(string respuesta) {
    return convertirAMinusculas(respuesta) == convertirAMinusculas(this->textoOriginal);
}

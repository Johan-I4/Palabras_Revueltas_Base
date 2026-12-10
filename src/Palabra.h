#ifndef PALABRA_H
#define PALABRA_H

#include <string>
#include <vector>
#include "Enums.h"

class Palabra {
private:
    std::string textoOriginal;
    std::string textoRevuelto;
    TipoEjercicio tipo;

public:
    Palabra(std::string textoOriginal = "");
    ~Palabra();

    std::string getTextoOriginal();
    std::string getTextoRevuelto();
    void setTextoRevuelto(std::string textoRevuelto);
    TipoEjercicio getTipo();
    void setTipo(TipoEjercicio tipo);

    void generarEjercicio(TipoEjercicio tipo);
    bool comprobar(std::string respuesta);
    bool contieneAcentos();

    static std::vector<std::string> separarLetras(std::string texto);
};

#endif // PALABRA_H

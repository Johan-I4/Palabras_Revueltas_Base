#ifndef CELDA_H
#define CELDA_H

#include <string>

class Celda {
private:
    std::string letraIngresada;
    bool letraProporcionada;

public:
    Celda();
    Celda(std::string letra, bool letraProporcionada);
    ~Celda();

    std::string getLetraIngresada() const;
    void setLetraIngresada(std::string letra);

    bool getLetraProporcionada() const;
    void setLetraProporcionada(bool letraProporcionada);

    bool guardarLetra(std::string letra);
    void definirLetraProporcionada(std::string letra);
    void restablecer();
};

#endif // CELDA_H
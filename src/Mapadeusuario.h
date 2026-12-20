#ifndef MAPADEUSUARIO_H
#define MAPADEUSUARIO_H
#include <iostream>
#include <map>
#include "Jugador.h"


class Mapadeusuario
{
    public:
       Mapadeusuario();
        ~Mapadeusuario();
        void agregarusuario(Jugador J);//ya esta
        void guardapartida();//ya esta
        void mostrartablero();//ya esta
        void leerarchivo();//ya esta

    protected:

    private:
        map <string, unsigned int> registro;
};

#endif // MAPADEUSUARIO_H

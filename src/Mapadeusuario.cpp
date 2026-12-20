#include "Mapadeusuario.h"
#include <iostream>
#include <fstream>

using namespace std;

Mapadeusuario::Mapadeusuario()
{
    //ctor
}

Mapadeusuario::~Mapadeusuario()
{
    //dtor
}



void Mapadeusuario::mostrartablero(){

    cout << "=== TABLERO DE PUNTOS ===" << endl;

    //Este ciclo for sirve para que cada pareja de datos dentro de registro, se imprima en el tablero
    for (const auto& [nombre, puntos] : registro) {
    cout << nombre << ": " << puntos << " pts" << endl;
}
}



void Mapadeusuario::agregarusuario(Jugador j)
{
    string usuario;
    cout << "\n=== AGREGAR USUARIO O PUNTAJE ===" << endl;
  try
    {
        //Checar si estaba registrado el ususario, y si si, se suman los puntos que ya tenía con los nuevos
        int puntos=registro.at(j.getNombreUsuario())+j.getPalabrasAcertadas();
        registro[j.getNombreUsuario()] = puntos;
    }
    catch(const std::out_of_range& ex)
    {
        //En caso de no estar registrado, se registra y se le asignan sus puntos
        registro[j.getNombreUsuario()] = j.getPalabrasAcertadas();
    }
}


void Mapadeusuario::leerarchivo()
{
    ifstream archivo("registro.txt");
    string nombre;
    int puntos;

    if (archivo.is_open())
    {
        while (archivo >> nombre >> puntos)
        {
            registro[nombre] = puntos;
        }

        archivo.close();
        cout << "\nArchivo leido correctamente." << endl;
    }
    else
    {
        cout << "\nNo se pudo abrir el archivo." << endl;
    }
}

void Mapadeusuario::guardapartida()
{
    ofstream archivo("registro.txt");

    if (archivo.is_open())
    {
        for (auto usuario : registro)
        {
            archivo << usuario.first << "|" << usuario.second << endl;
        }

        archivo.close();
        cout << "\nPartida guardada correctamente." << endl;
    }
    else
    {
        cout << "\nNo se pudo guardar el archivo." << endl;
    }
}


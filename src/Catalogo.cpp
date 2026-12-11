#include "Catalogo.h"
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;

Catalogo::Catalogo()
{
    indiceActual = 0;
    cargarPalabrasIniciales();
}

Catalogo::~Catalogo()
{
}

vector<Palabra> Catalogo::getPalabras()
    {
        return palabras;
    }

void Catalogo::setPalabras(vector<Palabra> nuevasPalabras)
{
    palabras = nuevasPalabras;
}

vector<Palabra> Catalogo::getPalabrasPartida()
{
    return palabrasPartida;
}

int Catalogo::getIndiceActual()
{
    return indiceActual;
}

void Catalogo::cargarPalabrasIniciales()
{
    palabras.clear();

    vector<string> listaBase =
    {
        "Arbol", "Camion", "Murcielago", "Computadora", "Programacion", "Elefante", "Teclado", "Lampara", "Musica", "Ventana",
        "Telefono", "Escuela", "Biblioteca", "Oceano", "Árbol", "Camión", "Lámpara", "Música", "Teléfono"
    };
    for (const string & texto: listaBase)
    {
        Palabra p(texto);
        agregarPalabra(p);
    }

}

bool Catalogo::validarPalabra(Palabra palabra)
{
    string texto= palabra.getTextoOriginal();

    if (texto.empty() || texto.length() < 3)
    {
        return false;
    }

    for (Palabra& p : palabras)
    {
        if (p.getTextoOriginal() == texto)
        {
            return false;
        }
    }

    return true;
}


bool Catalogo::agregarPalabra(Palabra palabra)
{
    if (validarPalabra(palabra))
        {
        palabras.push_back(palabra);
        return true;
        }
    return false;
}

void Catalogo::reiniciar()
 {
    indiceActual = 0;
    palabrasPartida.clear();

    if (palabras.empty())
        {
        return;
        }


vector<Palabra> mezcla = palabras;
unsigned seed = chrono::system_clock::now().time_since_epoch().count();
shuffle(mezcla.begin(), mezcla.end(), default_random_engine(seed));

int cantidad = min(5, static_cast<int>(mezcla.size()));

for (int i = 0; i < cantidad; i++)
    {
        Palabra p = mezcla[i];

        TipoEjercicio tipoAsignado;
        if (p.contieneAcentos())
        {
            tipoAsignado = TipoEjercicio::SIN_ACENTOS;
        }
        else
        {
            tipoAsignado = (i % 2 == 0) ? TipoEjercicio::DESORDENADA : TipoEjercicio::INCOMPLETA;
        }

        p.generarEjercicio(tipoAsignado);
        palabrasPartida.push_back(p);
    }
}

bool Catalogo::hayMasPalabras()
{
    return indiceActual < static_cast<int>(palabrasPartida.size());
}

Palabra Catalogo::obtenerSiguientePalabra()
{
    if (hayMasPalabras())
    {
        Palabra siguiente = palabrasPartida[indiceActual];
        indiceActual++;
        return siguiente;
    }
    return Palabra("");
}

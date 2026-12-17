#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Juego.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Juego juego;
    juego.ejecutar();
    return 0;
}

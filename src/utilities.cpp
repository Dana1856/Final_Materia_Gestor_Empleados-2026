/**
 * @file utilities.cpp
 * @brief Implementación simple y portable de limpieza y pausa de consola.
 */

#include "utilities.hpp"
#include <iostream>
#include <cstdlib>
#include <limits>

namespace company_manager
{
    void clearConsole()
    {
        int status = 0;

        #if defined(_WIN32) || defined(_WIN64)
            status = std::system("cls");
        #elif defined(__APPLE__) || defined(__linux__) || defined(__unix__)
            status = std::system("clear");
        #endif

        (void)status;
    }

    void pauseConsole()
    {
        std::cout << "\nPresione ENTER para continuar...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
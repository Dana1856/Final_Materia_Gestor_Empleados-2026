/**
 * @file main.cpp
 * @brief Punto de entrada mínimo de la aplicación mediante inicialización estática de Application.
 */

#include "application.hpp"

/**
 * @brief Función principal que instancia estáticamente la aplicación y delega el flujo de ejecución.
 * @return 0 al finalizar correctamente la ejecución del programa.
 */
int main()
{
    company_manager::Application application;
    application.run();
    return 0;
}
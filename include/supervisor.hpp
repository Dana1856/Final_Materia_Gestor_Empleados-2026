/**
 * @file supervisor.hpp
 * @brief Declaración de la clase derivada Supervisor (Encargado).
 */

#ifndef SUPERVISOR_HPP
#define SUPERVISOR_HPP

#include "employee.hpp"

namespace company_manager
{
    /**
     * @class Supervisor
     * @brief Representa a un empleado de categoría Encargado.
     */
    class Supervisor : public Employee
    {
    public:
        /**
         * @brief Devuelve la categoría "SUPERVISOR".
         * @return Cadena constante identificando el rol de Encargado.
         */
        std::string getCategory() const override;

        /**
         * @brief Implementa la labor del Encargado: supervisar tareas.
         */
        void work() const override;

        /**
         * @brief Recibe, imprime por consola y guarda una notificación exclusiva para Encargados.
         * @param message Mensaje dirigido a la categoría Encargado.
         */
        void receiveNotification(const std::string& message) override;
    };
}

#endif
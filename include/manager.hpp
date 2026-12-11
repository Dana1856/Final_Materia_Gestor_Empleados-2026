/**
 * @file manager.hpp
 * @brief Declaración de la clase derivada Manager (Gerente).
 */

#ifndef MANAGER_HPP
#define MANAGER_HPP

#include "employee.hpp"

namespace company_manager
{
    /**
     * @class Manager
     * @brief Representa a un empleado de categoría Gerente.
     * @details Hereda públicamente de Employee e implementa sus métodos virtuales puros
     * sobrescribiendo las entradas correspondientes en la vtable de Manager.
     */
    class Manager : public Employee
    {
    public:
        /**
         * @brief Devuelve la categoría "MANAGER".
         * @return Cadena constante identificando el rol de Gerente.
         */
        std::string getCategory() const override;

        /**
         * @brief Implementa la labor del Gerente: planificar estrategias.
         */
        void work() const override;

        /**
         * @brief Recibe, imprime por consola y guarda una notificación exclusiva para Gerentes.
         * @param message Mensaje dirigido a la categoría Gerente.
         */
        void receiveNotification(const std::string& message) override;
    };
}

#endif
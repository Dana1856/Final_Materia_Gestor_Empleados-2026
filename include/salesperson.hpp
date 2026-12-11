/**
 * @file salesperson.hpp
 * @brief Declaración de la clase derivada Salesperson (Vendedor).
 */

#ifndef SALESPERSON_HPP
#define SALESPERSON_HPP

#include "employee.hpp"

namespace company_manager
{
    /**
     * @class Salesperson
     * @brief Representa a un empleado de categoría Vendedor.
     */
    class Salesperson : public Employee
    {
    public:
        /**
         * @brief Devuelve la categoría "SALESPERSON".
         * @return Cadena constante identificando el rol de Vendedor.
         */
        std::string getCategory() const override;

        /**
         * @brief Implementa la labor del Vendedor: cerrar ventas.
         */
        void work() const override;

        /**
         * @brief Recibe, imprime por consola y guarda una notificación exclusiva para Vendedores.
         * @param message Mensaje dirigido a la categoría Vendedor.
         */
        void receiveNotification(const std::string& message) override;
    };
}

#endif
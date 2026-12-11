/**
 * @file salesperson.cpp
 * @brief Implementación polimórfica de la clase derivada Salesperson (Vendedor).
 */

#include "salesperson.hpp"
#include <iostream>

namespace company_manager
{
    std::string Salesperson::getCategory() const
    {
        return "SALESPERSON";
    }

    void Salesperson::work() const
    {
        std::cout << "[Vendedor - " << this->fullName << "] Cerrando ventas comerciales en el area: "
                  << this->workArea << ".\n";
    }

    void Salesperson::receiveNotification(const std::string& message)
    {
        this->lastNotification = message;
        std::cout << ">>> NOTIFICACION EXCLUSIVA [VENDEDOR] para " << this->fullName
                  << " (ID " << this->id << "): \"" << this->lastNotification << "\"\n";
    }
}
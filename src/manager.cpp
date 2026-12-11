/**
 * @file manager.cpp
 * @brief Implementación polimórfica de la clase derivada Manager (Gerente).
 */

#include "manager.hpp"
#include <iostream>

namespace company_manager
{
    std::string Manager::getCategory() const
    {
        return "MANAGER";
    }

    void Manager::work() const
    {
        std::cout << "[Gerente - " << this->fullName << "] Planificando estrategias corporativas en el area: "
                  << this->workArea << ".\n";
    }

    void Manager::receiveNotification(const std::string& message)
    {
        this->lastNotification = message;
        std::cout << ">>> NOTIFICACION EXCLUSIVA [GERENTE] para " << this->fullName
                  << " (ID " << this->id << "): \"" << this->lastNotification << "\"\n";
    }
}
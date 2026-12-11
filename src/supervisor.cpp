/**
 * @file supervisor.cpp
 * @brief Implementación polimórfica de la clase derivada Supervisor (Encargado).
 */

#include "supervisor.hpp"
#include <iostream>

namespace company_manager
{
    std::string Supervisor::getCategory() const
    {
        return "SUPERVISOR";
    }

    void Supervisor::work() const
    {
        std::cout << "[Encargado - " << this->fullName << "] Supervisando tareas operativas en el area: "
                  << this->workArea << ".\n";
    }

    void Supervisor::receiveNotification(const std::string& message)
    {
        this->lastNotification = message;
        std::cout << ">>> NOTIFICACION EXCLUSIVA [ENCARGADO] para " << this->fullName
                  << " (ID " << this->id << "): \"" << this->lastNotification << "\"\n";
    }
}
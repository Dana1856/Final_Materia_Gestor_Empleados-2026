/**
 * @file employee.cpp
 * @brief Implementación de los métodos base y serialización de la clase abstracta Employee.
 */

#include "employee.hpp"
#include <iostream>

namespace company_manager
{
    Employee::Employee()
        : id(0),
          fullName(""),
          phone(""),
          email(""),
          workArea(""),
          salary(0.0),
          lastNotification("SIN_NOTIFICACIONES")
    {
    }

    Employee::~Employee()
    {
    }

    void Employee::configureBase(
        int employeeId,
        const std::string& employeeFullName,
        const std::string& employeePhone,
        const std::string& employeeEmail,
        const std::string& employeeWorkArea,
        double employeeSalary
    )
    {
        this->id = employeeId;
        this->fullName = employeeFullName;
        this->phone = employeePhone;
        this->email = employeeEmail;
        this->workArea = employeeWorkArea;
        this->salary = employeeSalary;
    }

    void Employee::setLastNotification(const std::string& message)
    {
        if (message.empty())
        {
            this->lastNotification = "SIN_NOTIFICACIONES";
        }
        else
        {
            this->lastNotification = message;
        }
    }

    int Employee::getId() const
    {
        return this->id;
    }

    std::string Employee::getFullName() const
    {
        return this->fullName;
    }

    std::string Employee::getLastNotification() const
    {
        return this->lastNotification;
    }

    void Employee::showInformation() const
    {
        std::cout << "  [ID: " << this->id << "] "
                  << "Categoria: " << this->getCategory()
                  << " | Nombre: " << this->fullName
                  << " | Area: " << this->workArea
                  << " | Salario: $" << this->salary << "\n"
                  << "     Tel: " << this->phone
                  << " | Email: " << this->email << "\n"
                  << "     Ultima notificacion exclusiva: " << this->lastNotification << "\n";
    }

    std::string Employee::serialize() const
    {
        return "EMPLOYEE|" + this->getCategory() + "|"
               + std::to_string(this->id) + "|"
               + this->fullName + "|"
               + this->phone + "|"
               + this->email + "|"
               + this->workArea + "|"
               + std::to_string(this->salary) + "|"
               + this->lastNotification;
    }
}
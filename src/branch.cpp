#include "branch.hpp"
#include <iostream>

namespace company_manager
{
    Branch::Branch()
        : id(0),
          name(""),
          address(""),
          employeeCount(0)
    {
        int index = 0;
        while (index < MAX_ITEMS)
        {
            this->employees[index] = nullptr;
            index++;
        }
    }

    Branch::~Branch()
    {
        int index = 0;
        while (index < this->employeeCount)
        {
            if (this->employees[index] != nullptr)
            {
                delete this->employees[index];
                this->employees[index] = nullptr;
            }
            index++;
        }
    }

    void Branch::configure(int branchId, const std::string& branchName, const std::string& branchAddress)
    {
        this->id = branchId;
        this->name = branchName;
        this->address = branchAddress;
    }

    int Branch::getId() const
    {
        return this->id;
    }

    std::string Branch::getName() const
    {
        return this->name;
    }

    bool Branch::addEmployee(Employee* employee)
    {
        if (employee == nullptr || this->employeeCount >= MAX_ITEMS)
        {
            return false;
        }

        if (this->findEmployee(employee->getId()) != nullptr)
        {
            return false;
        }

        this->employees[this->employeeCount] = employee;
        this->employeeCount++;
        return true;
    }

    Employee* Branch::findEmployee(int employeeId) const
    {
        int index = 0;
        while (index < this->employeeCount)
        {
            if (this->employees[index] != nullptr && this->employees[index]->getId() == employeeId)
            {
                return this->employees[index];
            }
            index++;
        }
        return nullptr;
    }

    int Branch::notifyByCategory(const std::string& category, const std::string& message)
    {
        int notifiedCount = 0;
        int index = 0;

        while (index < this->employeeCount)
        {
            if (this->employees[index] != nullptr && this->employees[index]->getCategory() == category)
            {
                this->employees[index]->receiveNotification(message);
                notifiedCount++;
            }
            index++;
        }

        return notifiedCount;
    }

    bool Branch::notifyEmployeeOfCategory(int employeeId, const std::string& category, const std::string& message)
    {
        Employee* target = this->findEmployee(employeeId);
        if (target == nullptr)
        {
            return false;
        }

        if (target->getCategory() != category)
        {
            return false;
        }

        target->receiveNotification(message);
        return true;
    }

    void Branch::executeWorkday() const
    {
        std::cout << "\n--- Ejecutando jornada laboral en Sucursal: " << this->name << " ---\n";
        if (this->employeeCount == 0)
        {
            std::cout << "No hay empleados asignados a esta sucursal.\n";
            return;
        }

        int index = 0;
        while (index < this->employeeCount)
        {
            if (this->employees[index] != nullptr)
            {
                this->employees[index]->work();
            }
            index++;
        }
    }

    void Branch::listEmployees() const
    {
        std::cout << "\n=== Empleados de Sucursal [" << this->id << "] " << this->name
                  << " (" << this->address << ") ===\n";

        if (this->employeeCount == 0)
        {
            std::cout << "  (Sin empleados registrados)\n";
            return;
        }

        int index = 0;
        while (index < this->employeeCount)
        {
            if (this->employees[index] != nullptr)
            {
                this->employees[index]->showInformation();
            }
            index++;
        }
    }

    int Branch::getEmployeeCount() const
    {
        return this->employeeCount;
    }

    Employee* Branch::getEmployeeByIndex(int index) const
    {
        if (index < 0 || index >= this->employeeCount)
        {
            return nullptr;
        }
        return this->employees[index];
    }

    std::string Branch::serialize() const
    {
        return "BRANCH|" + std::to_string(this->id) + "|" + this->name + "|" + this->address;
    }
}
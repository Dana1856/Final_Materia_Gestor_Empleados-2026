#include "company_manager.hpp"
#include <iostream>

namespace company_manager
{
    CompanyManager::CompanyManager()
        : branchCount(0)
    {
        int index = 0;
        while (index < MAX_ITEMS)
        {
            this->branches[index] = nullptr;
            index++;
        }
    }

    CompanyManager::~CompanyManager()
    {
        int index = 0;
        while (index < this->branchCount)
        {
            if (this->branches[index] != nullptr)
            {
                delete this->branches[index];
                this->branches[index] = nullptr;
            }
            index++;
        }
    }

    Branch* CompanyManager::createBranch(int branchId, const std::string& branchName, const std::string& branchAddress)
    {
        if (this->branchCount >= MAX_ITEMS)
        {
            return nullptr;
        }

        if (this->findBranch(branchId) != nullptr)
        {
            return nullptr;
        }

        Branch* newBranch = new Branch();
        newBranch->configure(branchId, branchName, branchAddress);

        this->branches[this->branchCount] = newBranch;
        this->branchCount++;
        return newBranch;
    }

    Branch* CompanyManager::findBranch(int branchId) const
    {
        int index = 0;
        while (index < this->branchCount)
        {
            if (this->branches[index] != nullptr && this->branches[index]->getId() == branchId)
            {
                return this->branches[index];
            }
            index++;
        }
        return nullptr;
    }

    Branch* CompanyManager::getBranchByIndex(int index) const
    {
        if (index < 0 || index >= this->branchCount)
        {
            return nullptr;
        }
        return this->branches[index];
    }

    int CompanyManager::getBranchCount() const
    {
        return this->branchCount;
    }

    void CompanyManager::listBranches() const
    {
        std::cout << "\n=== Sucursales Registradas (" << this->branchCount << ") ===\n";
        if (this->branchCount == 0)
        {
            std::cout << "  No existen sucursales cargadas.\n";
            return;
        }

        int index = 0;
        while (index < this->branchCount)
        {
            Branch* current = this->branches[index];
            if (current != nullptr)
            {
                std::cout << "  ID: " << current->getId()
                          << " | Nombre: " << current->getName()
                          << " | Cantidad de empleados: " << current->getEmployeeCount() << "\n";
            }
            index++;
        }
    }
}
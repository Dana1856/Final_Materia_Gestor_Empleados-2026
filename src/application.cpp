/**
 * @file application.cpp
 * @brief Implementación de Application: menú simplificado con switch, limpieza de consola y persistencia .txt.
 */

#include "application.hpp"
#include "utilities.hpp"
#include "manager.hpp"
#include "supervisor.hpp"
#include "salesperson.hpp"
#include <iostream>
#include <fstream>
#include <limits>

namespace company_manager
{
    Application::Application()
        : dataFilePath("datos_empresa.txt"),
          isRunning(true)
    {
    }

    void Application::clearInputBuffer() const
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::string Application::extractField(const std::string& line, std::size_t& position) const
    {
        std::string field = "";
        std::size_t length = line.length();

        while (position < length && line[position] != '|')
        {
            field += line[position];
            position++;
        }

        if (position < length && line[position] == '|')
        {
            position++;
        }

        return field;
    }

    void Application::loadDataFromFile()
    {
        std::ifstream inputFile(this->dataFilePath.c_str());
        if (!inputFile.is_open())
        {
            Branch* defaultBranch = this->manager.createBranch(1, "Sucursal Central", "Av. Colon 1500");
            if (defaultBranch != nullptr)
            {
                this->saveDataToFile();
            }
            return;
        }

        Branch* currentBranch = nullptr;
        std::string line = "";

        while (std::getline(inputFile, line))
        {
            if (line.empty())
            {
                continue;
            }

            std::size_t pos = 0;
            std::string recordType = this->extractField(line, pos);

            if (recordType == "BRANCH")
            {
                std::string idStr = this->extractField(line, pos);
                std::string name = this->extractField(line, pos);
                std::string address = this->extractField(line, pos);

                int branchId = std::stoi(idStr);
                currentBranch = this->manager.createBranch(branchId, name, address);
            }
            else if (recordType == "EMPLOYEE" && currentBranch != nullptr)
            {
                std::string category = this->extractField(line, pos);
                std::string idStr = this->extractField(line, pos);
                std::string fullName = this->extractField(line, pos);
                std::string phone = this->extractField(line, pos);
                std::string email = this->extractField(line, pos);
                std::string workArea = this->extractField(line, pos);
                std::string salaryStr = this->extractField(line, pos);
                std::string lastNotif = this->extractField(line, pos);

                int empId = std::stoi(idStr);
                double salary = std::stod(salaryStr);

                Employee* loadedEmployee = nullptr;

                if (category == "MANAGER")
                {
                    loadedEmployee = new Manager();
                }
                else if (category == "SUPERVISOR")
                {
                    loadedEmployee = new Supervisor();
                }
                else if (category == "SALESPERSON")
                {
                    loadedEmployee = new Salesperson();
                }

                if (loadedEmployee != nullptr)
                {
                    loadedEmployee->configureBase(empId, fullName, phone, email, workArea, salary);
                    loadedEmployee->setLastNotification(lastNotif);

                    if (!currentBranch->addEmployee(loadedEmployee))
                    {
                        delete loadedEmployee;
                    }
                }
            }
        }

        inputFile.close();

        if (this->manager.getBranchCount() == 0)
        {
            this->manager.createBranch(1, "Sucursal Central", "Av. Colon 1500");
            this->saveDataToFile();
        }
    }

    void Application::saveDataToFile() const
    {
        std::ofstream outputFile(this->dataFilePath.c_str());
        if (!outputFile.is_open())
        {
            std::cout << "[Error] No se pudo abrir '" << this->dataFilePath << "' para guardar.\n";
            return;
        }

        int branchIndex = 0;
        int totalBranches = this->manager.getBranchCount();

        while (branchIndex < totalBranches)
        {
            Branch* branch = this->manager.getBranchByIndex(branchIndex);
            if (branch != nullptr)
            {
                outputFile << branch->serialize() << "\n";

                int empIndex = 0;
                int totalEmployees = branch->getEmployeeCount();

                while (empIndex < totalEmployees)
                {
                    Employee* emp = branch->getEmployeeByIndex(empIndex);
                    if (emp != nullptr)
                    {
                        outputFile << emp->serialize() << "\n";
                    }
                    empIndex++;
                }
            }
            branchIndex++;
        }

        outputFile.close();
    }

    void Application::showMenu() const
    {
        std::cout << "=== GESTION DE EMPLEADOS ===\n"
                  << "1. Listar sucursales\n"
                  << "2. Crear sucursal\n"
                  << "3. Registrar empleado\n"
                  << "4. Listar empleados de sucursal\n"
                  << "5. Ejecutar jornada laboral\n"
                  << "6. Notificar por categoria\n"
                  << "0. Salir\n"
                  << "Opcion: ";
    }

    void Application::createBranchConsole()
    {
        int branchId = 0;
        std::string name = "";
        std::string address = "";

        std::cout << "--- Alta de Sucursal ---\n";
        std::cout << "ID de la sucursal: ";
        if (!(std::cin >> branchId))
        {
            this->clearInputBuffer();
            std::cout << "ID invalido.\n";
            return;
        }
        this->clearInputBuffer();

        std::cout << "Nombre: ";
        std::getline(std::cin, name);

        std::cout << "Direccion: ";
        std::getline(std::cin, address);

        Branch* created = this->manager.createBranch(branchId, name, address);
        if (created != nullptr)
        {
            this->saveDataToFile();
            std::cout << "Sucursal '" << name << "' guardada correctamente.\n";
        }
        else
        {
            std::cout << "Error: ID duplicado o capacidad maxima alcanzada.\n";
        }
    }

    void Application::registerEmployeeConsole()
    {
        this->manager.listBranches();
        int branchId = 0;
        std::cout << "\nID de sucursal destino: ";
        if (!(std::cin >> branchId))
        {
            this->clearInputBuffer();
            std::cout << "ID invalido.\n";
            return;
        }
        this->clearInputBuffer();

        Branch* branch = this->manager.findBranch(branchId);
        if (branch == nullptr)
        {
            std::cout << "Sucursal no encontrada.\n";
            return;
        }

        int categoryOption = 0;
        std::cout << "Categoria [1. Gerente | 2. Encargado | 3. Vendedor]: ";
        if (!(std::cin >> categoryOption))
        {
            this->clearInputBuffer();
            std::cout << "Opcion invalida.\n";
            return;
        }
        this->clearInputBuffer();

        Employee* newEmployee = nullptr;
        switch (categoryOption)
        {
            case 1:
                newEmployee = new Manager();
                break;
            case 2:
                newEmployee = new Supervisor();
                break;
            case 3:
                newEmployee = new Salesperson();
                break;
            default:
                std::cout << "Categoria no valida.\n";
                return;
        }

        int empId = 0;
        std::string fullName = "";
        std::string phone = "";
        std::string email = "";
        std::string workArea = "";
        double salary = 0.0;

        std::cout << "ID del empleado: ";
        if (!(std::cin >> empId))
        {
            this->clearInputBuffer();
            delete newEmployee;
            std::cout << "ID invalido.\n";
            return;
        }
        this->clearInputBuffer();

        std::cout << "Nombre y Apellido: ";
        std::getline(std::cin, fullName);

        std::cout << "Telefono: ";
        std::getline(std::cin, phone);

        std::cout << "Correo Electronico: ";
        std::getline(std::cin, email);

        std::cout << "Area de Trabajo: ";
        std::getline(std::cin, workArea);

        std::cout << "Salario: ";
        if (!(std::cin >> salary))
        {
            this->clearInputBuffer();
            delete newEmployee;
            std::cout << "Salario invalido.\n";
            return;
        }
        this->clearInputBuffer();

        newEmployee->configureBase(empId, fullName, phone, email, workArea, salary);

        if (branch->addEmployee(newEmployee))
        {
            this->saveDataToFile();
            std::cout << "Empleado registrado y guardado en archivo.\n";
        }
        else
        {
            delete newEmployee;
            std::cout << "Error: ID duplicado o sucursal llena.\n";
        }
    }

    void Application::listBranchEmployeesConsole() const
    {
        this->manager.listBranches();
        int branchId = 0;
        std::cout << "\nID de sucursal a consultar: ";
        if (!(std::cin >> branchId))
        {
            this->clearInputBuffer();
            std::cout << "ID invalido.\n";
            return;
        }
        this->clearInputBuffer();

        Branch* branch = this->manager.findBranch(branchId);
        if (branch != nullptr)
        {
            branch->listEmployees();
        }
        else
        {
            std::cout << "Sucursal no encontrada.\n";
        }
    }

    void Application::executeBranchWorkdayConsole() const
    {
        this->manager.listBranches();
        int branchId = 0;
        std::cout << "\nID de sucursal para jornada laboral: ";
        if (!(std::cin >> branchId))
        {
            this->clearInputBuffer();
            std::cout << "ID invalido.\n";
            return;
        }
        this->clearInputBuffer();

        Branch* branch = this->manager.findBranch(branchId);
        if (branch != nullptr)
        {
            branch->executeWorkday();
        }
        else
        {
            std::cout << "Sucursal no encontrada.\n";
        }
    }

    void Application::handleConsoleNotification()
    {
        this->manager.listBranches();
        int branchId = 0;
        std::cout << "\nID de la sucursal: ";
        if (!(std::cin >> branchId))
        {
            this->clearInputBuffer();
            std::cout << "ID invalido.\n";
            return;
        }
        this->clearInputBuffer();

        Branch* branch = this->manager.findBranch(branchId);
        if (branch == nullptr)
        {
            std::cout << "Sucursal no encontrada.\n";
            return;
        }

        int categoryOption = 0;
        std::cout << "Categoria [1. Gerente | 2. Encargado | 3. Vendedor]: ";
        if (!(std::cin >> categoryOption))
        {
            this->clearInputBuffer();
            std::cout << "Opcion invalida.\n";
            return;
        }
        this->clearInputBuffer();

        std::string targetCategory = "";
        switch (categoryOption)
        {
            case 1:
                targetCategory = "MANAGER";
                break;
            case 2:
                targetCategory = "SUPERVISOR";
                break;
            case 3:
                targetCategory = "SALESPERSON";
                break;
            default:
                std::cout << "Categoria invalida.\n";
                return;
        }

        int modeOption = 0;
        std::cout << "Alcance [1. Toda la categoria | 2. Empleado puntual]: ";
        if (!(std::cin >> modeOption))
        {
            this->clearInputBuffer();
            std::cout << "Opcion invalida.\n";
            return;
        }
        this->clearInputBuffer();

        std::string message = "";
        switch (modeOption)
        {
            case 1:
            {
                std::cout << "Mensaje para " << targetCategory << ": ";
                std::getline(std::cin, message);

                int count = branch->notifyByCategory(targetCategory, message);
                if (count > 0)
                {
                    this->saveDataToFile();
                    std::cout << "Notificados: " << count << " empleado(s). Guardado en archivo.\n";
                }
                else
                {
                    std::cout << "No hay empleados en la categoria " << targetCategory << ".\n";
                }
                break;
            }
            case 2:
            {
                int empId = 0;
                std::cout << "ID del empleado (" << targetCategory << "): ";
                if (!(std::cin >> empId))
                {
                    this->clearInputBuffer();
                    std::cout << "ID invalido.\n";
                    return;
                }
                this->clearInputBuffer();

                std::cout << "Mensaje personalizado: ";
                std::getline(std::cin, message);

                if (branch->notifyEmployeeOfCategory(empId, targetCategory, message))
                {
                    this->saveDataToFile();
                    std::cout << "Notificacion enviada y guardada.\n";
                }
                else
                {
                    std::cout << "Error: Empleado inexistente o no pertenece a " << targetCategory << ".\n";
                }
                break;
            }
            default:
                std::cout << "Modo de envio no valido.\n";
                break;
        }
    }

    void Application::run()
    {
        this->loadDataFromFile();

        while (this->isRunning)
        {
            clearConsole();
            this->showMenu();
            int option = 0;

            if (!(std::cin >> option))
            {
                this->clearInputBuffer();
                std::cout << "Entrada invalida. Ingrese un numero.\n";
                pauseConsole();
                continue;
            }
            this->clearInputBuffer();
            clearConsole();

            switch (option)
            {
                case 1:
                    this->manager.listBranches();
                    pauseConsole();
                    break;
                case 2:
                    this->createBranchConsole();
                    pauseConsole();
                    break;
                case 3:
                    this->registerEmployeeConsole();
                    pauseConsole();
                    break;
                case 4:
                    this->listBranchEmployeesConsole();
                    pauseConsole();
                    break;
                case 5:
                    this->executeBranchWorkdayConsole();
                    pauseConsole();
                    break;
                case 6:
                    this->handleConsoleNotification();
                    pauseConsole();
                    break;
                case 0:
                    this->saveDataToFile();
                    this->isRunning = false;
                    std::cout << "Datos guardados. Cerrando aplicacion.\n";
                    break;
                default:
                    std::cout << "Opcion fuera de rango.\n";
                    pauseConsole();
                    break;
            }
        }
    }
}
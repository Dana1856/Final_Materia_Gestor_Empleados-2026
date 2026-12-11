/**
 * @file application.hpp
 * @brief Declaración de la clase Application que controla el flujo de usuario y la persistencia en archivo .txt.
 */

#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include <string>
#include "company_manager.hpp"

namespace company_manager
{
    /**
     * @class Application
     * @brief Controlador principal de la aplicación de consola y responsable de la persistencia en .txt.
     */
    class Application
    {
    private:
        CompanyManager manager;
        std::string dataFilePath;
        bool isRunning;

        /**
         * @brief Imprime de forma limpia y compacta las opciones del menú principal.
         */
        void showMenu() const;

        /**
         * @brief Lee el archivo .txt al iniciar la ejecución y reconstruye sucursales y empleados en memoria.
         */
        void loadDataFromFile();
        
        /**
         * @brief Vuelca el estado completo de sucursales, empleados y notificaciones al archivo .txt.
         */
        void saveDataToFile() const;

        /**
         * @brief Solicita ID de sucursal y lista todos los empleados asignados a ella.
         */
        void listBranchEmployeesConsole() const;

        /**
         * @brief Solicita ID de sucursal y ejecuta la jornada laboral polimórfica de su personal.
         */
        void executeBranchWorkdayConsole() const;

        /**
         * @brief Gestiona el flujo de envío de notificaciones personalizadas por consola y las persiste.
         */
        void handleConsoleNotification();

        /**
         * @brief Solicita datos por consola para dar de alta un nuevo empleado en una sucursal y guarda cambios.
         */
        void registerEmployeeConsole();

        /**
         * @brief Solicita datos por consola para crear una nueva sucursal y persiste en el archivo .txt.
         */
        void createBranchConsole();

        /**
         * @brief Extrae un campo delimitado por '|' de una línea de texto avanzando el índice con while.
         * @param line Línea completa leída del archivo .txt.
         * @param position Posición actual de lectura (se actualiza por referencia al siguiente campo).
         * @return Subcadena extraída hasta el siguiente '|' o fin de línea.
         */
        std::string extractField(const std::string& line, std::size_t& position) const;

        /**
         * @brief Limpia el buffer de entrada estándar tras lecturas numéricas fallidas o saltos de línea.
         */
        void clearInputBuffer() const;

        public:
        /**
         * @brief Constructor que establece la ruta del archivo de persistencia y el estado inicial.
         */
        Application();

        /**
         * @brief Inicia el ciclo principal de ejecución de la aplicación con limpieza de pantalla entre acciones.
         */
        void run();
    };
}

#endif
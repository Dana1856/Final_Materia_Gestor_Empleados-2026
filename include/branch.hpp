#ifndef BRANCH_HPP
#define BRANCH_HPP

#include <string>
#include "employee.hpp"

namespace company_manager
{
    const int MAX_ITEMS = 256;

    /**
     * @class Branch
     * @brief Modela una sucursal de la empresa que administra hasta 256 empleados.
     * @details Mantiene una relación de composición fuerte: Branch es propietaria de los punteros
     * almacenados en employees[256] y libera su memoria dinámica en el destructor.
     */
    class Branch
    {
    private:
        int id;
        std::string name;
        std::string address;
        Employee* employees[MAX_ITEMS];
        int employeeCount;

    public:
        Branch();

        ~Branch();

        /**
         * @brief Configura los datos identificatorios de la sucursal.
         * @param branchId Identificador único de la sucursal.
         * @param branchName Nombre comercial de la sucursal.
         * @param branchAddress Dirección física de la sucursal.
         */
        void configure(int branchId, const std::string& branchName, const std::string& branchAddress);

        /**
         * @brief Obtiene el ID de la sucursal.
         * @return Entero con el identificador.
         */
        int getId() const;

        /**
         * @brief Obtiene el nombre de la sucursal.
         * @return Cadena con el nombre.
         */
        std::string getName() const;

        /**
         * @brief Agrega un empleado instanciado dinámicamente al arreglo fijo de la sucursal.
         * @param employee Puntero simple a una instancia concreta de Employee.
         * @return true si se agregó correctamente; false si el arreglo alcanzó MAX_ITEMS o el puntero es nulo.
         */
        bool addEmployee(Employee* employee);

        /**
         * @brief Busca un empleado por su identificador dentro de la sucursal usando un bucle while.
         * @param employeeId ID del empleado buscado.
         * @return Puntero simple al empleado si existe, o nullptr en caso contrario.
         */
        Employee* findEmployee(int employeeId) const;

        /**
         * @brief Envía una notificación exclusivamente a todos los empleados de una categoría dada.
         * @details Garantiza el aislamiento entre categorías: el resto de roles no recibe ni modifica su mensaje.
         * @param category Categoría destino ("MANAGER", "SUPERVISOR" o "SALESPERSON").
         * @param message Texto personalizado de la notificación.
         * @return Cantidad de empleados de esa categoría que recibieron el mensaje.
         */
        int notifyByCategory(const std::string& category, const std::string& message);

        /**
         * @brief Envía una notificación a un empleado puntual validando que pertenezca a la categoría indicada.
         * @param employeeId ID del empleado destinatario.
         * @param category Categoría exigida para permitir el envío.
         * @param message Texto personalizado de la notificación.
         * @return true si el empleado existe, coincide con la categoría y fue notificado; false si no.
         */
        bool notifyEmployeeOfCategory(int employeeId, const std::string& category, const std::string& message);

        /**
         * @brief Recorre la plantilla con while e invoca polimórficamente work() en cada empleado.
         */
        void executeWorkday() const;

        /**
         * @brief Muestra por consola el listado completo de empleados de la sucursal.
         */
        void listEmployees() const;

        /**
         * @brief Devuelve la cantidad actual de empleados cargados en la sucursal.
         * @return Entero entre 0 y 256.
         */
        int getEmployeeCount() const;

        /**
         * @brief Accede a un empleado por su posición en el arreglo interno.
         * @param index Índice en el rango [0, employeeCount - 1].
         * @return Puntero simple al empleado o nullptr si el índice es inválido.
         */
        Employee* getEmployeeByIndex(int index) const;

        /**
         * @brief Serializa los datos de la sucursal en formato delimitado por '|' para el archivo .txt.
         * @return Línea de texto con los datos de la sucursal.
         */
        std::string serialize() const;
    };
}

#endif
/**
 * @file employee.hpp
 * @brief Declaración de la clase base abstracta Employee para la gestión polimórfica del personal.
 */

#ifndef EMPLOYEE_HPP
#define EMPLOYEE_HPP

#include <string>

namespace company_manager
{
    /**
     * @class Employee
     * @brief Clase base abstracta que modela la interfaz común y atributos compartidos de un empleado.
     * @details Al declarar métodos virtuales puros (= 0), el compilador construye una tabla de métodos
     * virtuales (vtable) por cada subclase concreta e impide instanciar objetos de tipo Employee directamente.
     */
    class Employee
    {
    protected:
        int id;
        std::string fullName;
        std::string phone;
        std::string email;
        std::string workArea;
        double salary;
        std::string lastNotification;

    public:

        Employee();

        virtual ~Employee();

        /**
         * @brief Configura los datos base comunes a todas las categorías de empleados.
         * @param employeeId Identificador numérico único del empleado.
         * @param employeeFullName Nombre y apellido del empleado.
         * @param employeePhone Teléfono de contacto.
         * @param employeeEmail Correo electrónico institucional o personal.
         * @param employeeWorkArea Área o sector asignado dentro de la sucursal.
         * @param employeeSalary Remuneración base mensual.
         */
        void configureBase(
            int employeeId,
            const std::string& employeeFullName,
            const std::string& employeePhone,
            const std::string& employeeEmail,
            const std::string& employeeWorkArea,
            double employeeSalary
        );

        /**
         * @brief Asigna directamente la última notificación almacenada (usado al deserializar desde archivo).
         * @param message Texto de la notificación recuperada.
         */
        void setLastNotification(const std::string& message);

        /**
         * @brief Obtiene el identificador único del empleado.
         * @return Entero con el ID del empleado.
         */
        int getId() const;

        /**
         * @brief Obtiene el nombre completo del empleado.
         * @return Cadena con nombre y apellido.
         */
        std::string getFullName() const;

        /**
         * @brief Obtiene la última notificación exclusiva recibida por el empleado.
         * @return Cadena con el mensaje almacenado.
         */
        std::string getLastNotification() const;

        /**
         * @brief Devuelve el nombre de la categoría concreta del empleado.
         * @return Cadena identificadora de la categoría ("MANAGER", "SUPERVISOR", "SALESPERSON").
         */
        virtual std::string getCategory() const = 0;

        /**
         * @brief Ejecuta la tarea laboral específica de la categoría mediante despacho dinámico.
         */
        virtual void work() const = 0;

        /**
         * @brief Procesa y almacena una notificación exclusiva para la categoría del empleado.
         * @param message Mensaje personalizado emitido desde consola.
         */
        virtual void receiveNotification(const std::string& message) = 0;

        /**
         * @brief Imprime por consola todos los datos personales, laborales y última notificación.
         */
        virtual void showInformation() const;

        /**
         * @brief Serializa el estado completo del empleado en una línea delimitada por '|' para persistencia.
         * @return Cadena formateada lista para escribirse en archivo .txt.
         */
        std::string serialize() const;
    };
}

#endif
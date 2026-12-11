/**
 * @file company_manager.hpp
 * @brief Declaración de la clase CompanyManager (GestorEmpresa) que administra las sucursales.
 */

#ifndef COMPANY_MANAGER_HPP
#define COMPANY_MANAGER_HPP

#include <string>
#include "branch.hpp"

namespace company_manager
{
    /**
     * @class CompanyManager
     * @brief Administra el conjunto de sucursales de la empresa mediante un arreglo fijo de punteros simples.
     */
    class CompanyManager
    {
    private:
        Branch* branches[MAX_ITEMS];
        int branchCount;

    public:

        CompanyManager();

        ~CompanyManager();

        /**
         * @brief Crea una nueva sucursal en memoria dinámica y la registra en el arreglo fijo.
         * @param branchId Identificador único de la sucursal.
         * @param branchName Nombre de la sucursal.
         * @param branchAddress Dirección de la sucursal.
         * @return Puntero simple a la sucursal creada, o nullptr si se alcanzó el límite o el ID ya existe.
         */
        Branch* createBranch(int branchId, const std::string& branchName, const std::string& branchAddress);

        /**
         * @brief Busca una sucursal por su ID recorriendo el arreglo con while.
         * @param branchId Identificador de la sucursal buscada.
         * @return Puntero simple a Branch o nullptr si no se encuentra.
         */
        Branch* findBranch(int branchId) const;

        /**
         * @brief Obtiene una sucursal según su posición en el arreglo interno.
         * @param index Índice en el rango [0, branchCount - 1].
         * @return Puntero simple a Branch o nullptr si está fuera de rango.
         */
        Branch* getBranchByIndex(int index) const;

        /**
         * @brief Devuelve la cantidad total de sucursales registradas.
         * @return Entero entre 0 y 256.
         */
        int getBranchCount() const;

        /**
         * @brief Lista por consola todas las sucursales registradas y su cantidad de empleados.
         */
        void listBranches() const;
    };
}

#endif
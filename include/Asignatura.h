/**
 * @file Asignatura.h
 * @brief TDA Asignatura. RESPONSABLE: Pablo
 *
 * Una asignatura se identifica por su código (único). El orden (operator<)
 * se define por código para poder guardarlas en un set<Asignatura> sin duplicados.
 */
#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <string>
#include <iostream>

class Asignatura {
private:
    std::string codigo;   ///< Identificador único (p.ej. "ED")
    std::string nombre;   ///< Nombre completo
    int creditos;         ///< Créditos ECTS

public:
    /** @brief Constructor por defecto */
    Asignatura();

    /**
     * @brief Constructor solo con código. Sirve para BUSCAR en el set:
     *        asignaturas.find(Asignatura("ED"))
     */
    explicit Asignatura(const std::string& codigo);

    /** @brief Constructor completo */
    Asignatura(const std::string& codigo, const std::string& nombre, int creditos);

    std::string getCodigo() const;
    std::string getNombre() const;
    int getCreditos() const;

    /**
     * @brief Criterio de orden: por código (lexicográfico).
     * @note Justificar en la memoria por qué se ordena por código y no por nombre.
     */
    bool operator<(const Asignatura& otra) const;

    /** @brief Muestra la asignatura por pantalla */
    void mostrar() const;
};

#endif

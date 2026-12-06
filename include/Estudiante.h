/**
 * @file Estudiante.h
 * @brief TDA Estudiante. RESPONSABLE: Pablo
 *
 * Además de sus datos, cada estudiante guarda el set de códigos de las
 * asignaturas en las que está matriculado (índice inverso), para que
 * "consultar asignaturas de un estudiante" sea directo.
 */
#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <string>
#include <set>
#include <iostream>

class Estudiante {
private:
    int id;                              ///< Identificador único
    std::string nombre;                  ///< Nombre completo
    std::set<std::string> asignaturas;   ///< Códigos de asignaturas matriculadas

public:
    /** @brief Constructor por defecto (necesario para algunos usos de map) */
    Estudiante();

    /** @brief Constructor con id y nombre */
    Estudiante(int id, const std::string& nombre);

    int getId() const;
    std::string getNombre() const;

    /**
     * @brief Añade un código de asignatura.
     * @return false si ya estaba (matrícula duplicada)
     */
    bool anadirAsignatura(const std::string& codigo);

    /**
     * @brief Quita un código de asignatura.
     * @return false si no estaba matriculado
     */
    bool quitarAsignatura(const std::string& codigo);

    /** @brief Asignaturas en las que está matriculado */
    const std::set<std::string>& getAsignaturas() const;

    /** @brief Orden por id (por si se usa en un set) */
    bool operator<(const Estudiante& otro) const;

    /** @brief Muestra el estudiante por pantalla */
    void mostrar() const;
};

#endif

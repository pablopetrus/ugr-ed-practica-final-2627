/**
 * @file SistemaMatriculas.h
 * @brief Clase principal del sistema. RESPONSABLE: Lucas
 *
 * CONTRATO: todas las operaciones devuelven bool (true = OK, false = error)
 * y NO imprimen mensajes de error; eso lo hace el menú (main.cpp).
 * Los listados sí imprimen.
 */
#ifndef SISTEMA_MATRICULAS_H
#define SISTEMA_MATRICULAS_H

#include <map>
#include <set>
#include <string>
#include "Estudiante.h"
#include "Asignatura.h"

class SistemaMatriculas {
private:
    std::map<int, Estudiante> estudiantes;               ///< ID -> Estudiante (búsqueda O(log n), listado ordenado por ID)
    std::set<Asignatura> asignaturas;                    ///< Asignaturas sin duplicados, ordenadas por código
    std::map<std::string, std::set<int>> matriculas;     ///< Código asignatura -> IDs matriculados

public:
    SistemaMatriculas();

    /* ----- Estudiantes ----- */
    /** @return false si el id ya existe */
    bool altaEstudiante(int id, const std::string& nombre);
    /** @return false si no existe. Borra también todas sus matrículas */
    bool bajaEstudiante(int id);
    bool existeEstudiante(int id) const;

    /* ----- Asignaturas ----- */
    /** @return false si ya existe una con ese código */
    bool crearAsignatura(const Asignatura& a);
    /** @return false si no existe. Desmatricula a todos sus alumnos */
    bool eliminarAsignatura(const std::string& codigo);
    bool existeAsignatura(const std::string& codigo) const;

    /* ----- Matrículas ----- */
    /** @return false si no existe el alumno/asignatura o ya estaba matriculado */
    bool matricular(int id, const std::string& codigo);
    /** @return false si no existe el alumno/asignatura o no estaba matriculado */
    bool desmatricular(int id, const std::string& codigo);

    /* ----- Consultas ----- */
    void listarEstudiantes() const;
    void listarAsignaturas() const;
    /** @return false si el estudiante no existe */
    bool asignaturasDeEstudiante(int id) const;
    /** @return false si la asignatura no existe */
    bool estudiantesPorAsignatura(const std::string& codigo) const;

    /* ----- Acceso de solo lectura (para los módulos opcionales) ----- */
    const std::map<int, Estudiante>& getEstudiantes() const;
    const std::set<Asignatura>& getAsignaturas() const;
    const std::map<std::string, std::set<int>>& getMatriculas() const;

    /* ----- Ficheros ----- */
    /**
     * @brief Carga los tres ficheros de data/ (formato descrito en cada fichero).
     * @return false si algún fichero no se puede abrir
     */
    bool cargarFicheros(const std::string& fEstudiantes,
                        const std::string& fAsignaturas,
                        const std::string& fMatriculas);
};

#endif

/**
 * @file test_integracion.cpp
 * @brief Pruebas del contrato del sistema completo. Ejecutar al unir los 3 modulos.
 * @note Actualmente dependientes de la implementacion de SistemaMatriculas (Lucas).
 */
#include "SistemaMatriculas.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    SistemaMatriculas s;
    assert(s.altaEstudiante(2, "Luis"));
    assert(s.altaEstudiante(1, "Ana"));
    assert(!s.altaEstudiante(1, "Otra Ana"));
    assert(s.existeEstudiante(1));
    assert(!s.existeEstudiante(999));
    assert(s.getEstudiantes().begin()->first == 1); // map ordenado por clave

    assert(s.crearAsignatura(Asignatura("ED", "Estructuras de Datos", 6)));
    assert(s.crearAsignatura(Asignatura("BD", "Bases de Datos", 6)));
    assert(!s.crearAsignatura(Asignatura("ED", "Titulo repetido", 12)));
    assert(s.existeAsignatura("ED"));
    assert(!s.existeAsignatura("XX"));

    assert(s.matricular(1, "ED"));
    assert(!s.matricular(1, "ED")); // evita duplicados
    assert(!s.matricular(999, "ED"));
    assert(!s.matricular(1, "XX"));
    assert(s.matricular(2, "ED"));
    assert(s.getMatriculas().at("ED").size() == 2);
    assert(s.getEstudiantes().at(1).getAsignaturas().count("ED") == 1);
    assert(!s.desmatricular(1, "XX"));
    assert(!s.desmatricular(1, "BD"));
    assert(s.desmatricular(1, "ED"));
    assert(!s.desmatricular(1, "ED"));
    assert(s.matricular(1, "ED"));
    assert(s.asignaturasDeEstudiante(1));
    assert(!s.asignaturasDeEstudiante(999));
    assert(s.estudiantesPorAsignatura("ED"));
    assert(!s.estudiantesPorAsignatura("XX"));

    // Borrar estudiante con matrículas debe limpiar también el índice por asignatura.
    assert(s.bajaEstudiante(1));
    assert(!s.bajaEstudiante(1));
    assert(s.getMatriculas().at("ED").count(1) == 0);
    assert(s.getMatriculas().at("ED").count(2) == 1);

    // Borrar asignatura debe eliminar su código de todos los estudiantes.
    assert(s.eliminarAsignatura("ED"));
    assert(!s.eliminarAsignatura("ED"));
    assert(!s.existeAsignatura("ED"));
    assert(s.getEstudiantes().at(2).getAsignaturas().count("ED") == 0);

    // Verificacion basica de los ficheros ficticios con carga.
    SistemaMatriculas desdeFicheros;
    assert(desdeFicheros.cargarFicheros("data/estudiantes.txt", "data/asignaturas.txt", "data/matriculas.txt"));
    assert(desdeFicheros.getEstudiantes().size() == 30);
    assert(desdeFicheros.getAsignaturas().size() == 10);
    assert(desdeFicheros.getMatriculas().at("ED").count(1) == 1);

    std::cout << "OK: pruebas de integracion superadas.\n";
    return 0;
}

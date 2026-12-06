/**
 * @file test_modelos.cpp
 * @brief Pruebas independientes para Estudiante y Asignatura (parte de Pablo).
 * Ejecutar con: make test-modelos
 */
#include "Estudiante.h"
#include "Asignatura.h"

#include <cassert>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

int main() {
    // Asignatura: constructores y getters
    const Asignatura vacia;
    assert(vacia.getCodigo().empty());
    assert(vacia.getNombre().empty());
    assert(vacia.getCreditos() == 0);

    const Asignatura ed("ED", "Estructuras de Datos", 6);
    assert(ed.getCodigo() == "ED");
    assert(ed.getNombre() == "Estructuras de Datos");
    assert(ed.getCreditos() == 6);
    assert(Asignatura("ED").getCodigo() == "ED");

    // Orden por CODIGO: no por nombre, ni por creditos.
    const Asignatura al("AL", "Algebra", 6);
    const Asignatura edDuplicada("ED", "Nombre diferente", 12);
    assert(al < ed);
    assert(!(ed < al));
    assert(!(ed < edDuplicada));
    assert(!(edDuplicada < ed));
    std::set<Asignatura> catalogo;
    assert(catalogo.insert(ed).second);
    assert(catalogo.insert(al).second);
    assert(!catalogo.insert(edDuplicada).second);
    assert(catalogo.size() == 2);
    assert(catalogo.begin()->getCodigo() == "AL");
    assert(catalogo.find(Asignatura("ED")) != catalogo.end());

    // Estudiante: datos, set sin duplicados, borrado y orden por ID.
    const Estudiante estudianteVacio;
    assert(estudianteVacio.getId() == 0);
    assert(estudianteVacio.getNombre().empty());

    Estudiante ana(15, "Ana Lopez");
    assert(ana.getId() == 15);
    assert(ana.getNombre() == "Ana Lopez");
    assert(ana.getAsignaturas().empty());
    assert(ana.anadirAsignatura("ED"));
    assert(ana.anadirAsignatura("AL"));
    assert(!ana.anadirAsignatura("ED"));
    assert(ana.getAsignaturas().size() == 2);
    assert(*ana.getAsignaturas().begin() == "AL");
    assert(!ana.quitarAsignatura("BD"));
    assert(ana.quitarAsignatura("AL"));
    assert(!ana.quitarAsignatura("AL"));
    assert(ana.getAsignaturas().count("ED") == 1);

    const Estudiante alumnoMenor(2, "Zeta");
    const Estudiante alumnoMayor(20, "Aaa");
    assert(alumnoMenor < ana);
    assert(ana < alumnoMayor);
    assert(!(ana < Estudiante(15, "Otro nombre")));
    std::set<Estudiante> conjunto;
    assert(conjunto.insert(ana).second);
    assert(!conjunto.insert(Estudiante(15, "Duplicado")).second);
    assert(conjunto.size() == 1);

    // Mostrar: debe incluir informacion util y no alterar el contenido.
    std::ostringstream salida;
    std::streambuf* anterior = std::cout.rdbuf(salida.rdbuf());
    ed.mostrar();
    ana.mostrar();
    std::cout.rdbuf(anterior);
    const std::string texto = salida.str();
    assert(texto.find("ED") != std::string::npos);
    assert(texto.find("6 ECTS") != std::string::npos);
    assert(texto.find("15") != std::string::npos);
    assert(texto.find("Ana Lopez") != std::string::npos);
    assert(texto.find("ED", texto.find("Ana Lopez")) != std::string::npos);

    std::cout << "OK: pruebas Estudiante/Asignatura superadas.\n";
    return 0;
}

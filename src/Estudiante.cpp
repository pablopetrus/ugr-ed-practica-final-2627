/** @file Estudiante.cpp  @brief Implementación de Estudiante. RESPONSABLE: Pablo */
#include "Estudiante.h"
using namespace std;

Estudiante::Estudiante() : id(0) {}
Estudiante::Estudiante(int id, const string& nombre) : id(id), nombre(nombre) {}

int Estudiante::getId() const { return id; }
string Estudiante::getNombre() const { return nombre; }

bool Estudiante::anadirAsignatura(const string& codigo) {
    // TODO (Pablo) pista: set::insert devuelve un pair<iterator,bool>
    return false;
}

bool Estudiante::quitarAsignatura(const string& codigo) {
    // TODO (Pablo) pista: set::erase(clave) devuelve cuántos borró
    return false;
}

const set<string>& Estudiante::getAsignaturas() const { return asignaturas; }

bool Estudiante::operator<(const Estudiante& otro) const {
    // TODO (Pablo)
    return false;
}

void Estudiante::mostrar() const {
    // TODO (Pablo)
}

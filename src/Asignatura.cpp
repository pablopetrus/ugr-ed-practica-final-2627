/** @file Asignatura.cpp  @brief Implementación de Asignatura. RESPONSABLE: Pablo */
#include "Asignatura.h"
using namespace std;

Asignatura::Asignatura() : creditos(0) {}
Asignatura::Asignatura(const string& codigo) : codigo(codigo), creditos(0) {}
Asignatura::Asignatura(const string& codigo, const string& nombre, int creditos)
    : codigo(codigo), nombre(nombre), creditos(creditos) {}

string Asignatura::getCodigo() const { return codigo; }
string Asignatura::getNombre() const { return nombre; }
int Asignatura::getCreditos() const { return creditos; }

bool Asignatura::operator<(const Asignatura& otra) const {
    // TODO (Pablo)
    return false;
}

void Asignatura::mostrar() const {
    // TODO (Pablo)
}

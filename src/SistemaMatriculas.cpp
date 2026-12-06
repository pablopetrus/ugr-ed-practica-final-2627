/** @file SistemaMatriculas.cpp  @brief Implementación del sistema. RESPONSABLE: Lucas */
#include "SistemaMatriculas.h"
#include <fstream>
#include <iostream>
using namespace std;

SistemaMatriculas::SistemaMatriculas() {}

bool SistemaMatriculas::altaEstudiante(int id, const string& nombre) { /* TODO */ return false; }
bool SistemaMatriculas::bajaEstudiante(int id) { /* TODO */ return false; }
bool SistemaMatriculas::existeEstudiante(int id) const { /* TODO */ return false; }

bool SistemaMatriculas::crearAsignatura(const Asignatura& a) { /* TODO */ return false; }
bool SistemaMatriculas::eliminarAsignatura(const string& codigo) { /* TODO */ return false; }
bool SistemaMatriculas::existeAsignatura(const string& codigo) const { /* TODO */ return false; }

bool SistemaMatriculas::matricular(int id, const string& codigo) { /* TODO */ return false; }
bool SistemaMatriculas::desmatricular(int id, const string& codigo) { /* TODO */ return false; }

void SistemaMatriculas::listarEstudiantes() const { /* TODO */ }
void SistemaMatriculas::listarAsignaturas() const { /* TODO */ }
bool SistemaMatriculas::asignaturasDeEstudiante(int id) const { /* TODO */ return false; }
bool SistemaMatriculas::estudiantesPorAsignatura(const string& codigo) const { /* TODO */ return false; }

const map<int, Estudiante>& SistemaMatriculas::getEstudiantes() const { return estudiantes; }
const set<Asignatura>& SistemaMatriculas::getAsignaturas() const { return asignaturas; }
const map<string, set<int>>& SistemaMatriculas::getMatriculas() const { return matriculas; }

bool SistemaMatriculas::cargarFicheros(const string& fEstudiantes,
                                       const string& fAsignaturas,
                                       const string& fMatriculas) {
    // TODO (Lucas): leer los tres ficheros (saltar líneas que empiezan por '#')
    return false;
}

/**
 * @file main.cpp
 * @brief Menú interactivo por consola. RESPONSABLE: Victor
 *
 * Uso: ./build/bin/matriculas [data/estudiantes.txt data/asignaturas.txt data/matriculas.txt]
 */
#include <iostream>
#include <limits>
#include <string>
#include "SistemaMatriculas.h"
#include "Estadisticas.h"
#include "Expedientes.h"
#include "Historial.h"
#include "ListaEspera.h"
using namespace std;

/**
 * @brief Lee un entero en [min,max] repitiendo hasta que sea válido.
 * TODO (Victor): control de errores (cin.fail, cin.clear, cin.ignore)
 */
int leerEntero(const string& mensaje, int min, int max) {
    int x;
    cout << mensaje;
    cin >> x;
    return x;
}

/** @brief Lee una línea completa (para nombres con espacios) */
string leerLinea(const string& mensaje) {
    string s;
    cout << mensaje;
    getline(cin >> ws, s);
    return s;
}

void mostrarMenu() {
    cout << "\n===== SISTEMA DE MATRÍCULAS =====\n"
         << " 1. Alta estudiante\n"
         << " 2. Baja estudiante\n"
         << " 3. Crear asignatura\n"
         << " 4. Eliminar asignatura\n"
         << " 5. Matricular\n"
         << " 6. Desmatricular\n"
         << " 7. Listar estudiantes\n"
         << " 8. Listar asignaturas\n"
         << " 9. Asignaturas de un estudiante\n"
         << "10. Estudiantes de una asignatura\n"
         << "---- Opcionales ----\n"
         << "11. Estadísticas\n"
         << "12. Expedientes\n"
         << "13. Deshacer última operación\n"
         << "14. Plazas / lista de espera\n"
         << " 0. Salir\n";
}

int main(int argc, char* argv[]) {
    SistemaMatriculas sistema;

    string fe = "data/estudiantes.txt", fa = "data/asignaturas.txt", fm = "data/matriculas.txt";
    if (argc == 4) { fe = argv[1]; fa = argv[2]; fm = argv[3]; }
    if (!sistema.cargarFicheros(fe, fa, fm))
        cerr << "Aviso: no se pudieron cargar los ficheros de datos.\n";

    int opcion;
    do {
        mostrarMenu();
        opcion = leerEntero("Opción: ", 0, 14);
        switch (opcion) {
            case 1: { /* TODO */ break; }
            case 2: { /* TODO */ break; }
            case 3: { /* TODO */ break; }
            case 4: { /* TODO */ break; }
            case 5: { /* TODO */ break; }
            case 6: { /* TODO */ break; }
            case 7: sistema.listarEstudiantes(); break;
            case 8: sistema.listarAsignaturas(); break;
            case 9: { /* TODO */ break; }
            case 10: { /* TODO */ break; }
            case 11: case 12: case 13: case 14: { /* TODO */ break; }
            case 0: cout << "Adiós.\n"; break;
        }
    } while (opcion != 0);

    return 0;
}

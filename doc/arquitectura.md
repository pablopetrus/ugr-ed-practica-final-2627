# Practica Final ED - Sistema de gestion de matriculas

## Objetivo

Gestionar estudiantes, asignaturas y matriculas sin duplicados, con busquedas eficientes.
El proyecto separa las entidades (`Estudiante`, `Asignatura`) del servicio
`SistemaMatriculas`, que coordina los indices y las operaciones de matricula.

## Parte de Pablo: clases de dominio

- `Asignatura`: `codigo`, `nombre` y `creditos`. Su `operator<` compara SOLO
  `codigo`, identificador estable y unico. En un `set<Asignatura>`, dos objetos
  con el mismo codigo se consideran equivalentes aunque tengan otro nombre o ECTS.
- `Estudiante`: `id`, `nombre` y `set<string> asignaturas`. Los codigos de las
  materias matriculadas se guardan en un conjunto ordenado sin duplicados.
  `anadirAsignatura` devuelve el bool de `set::insert`; `quitarAsignatura`
  devuelve si `set::erase` ha borrado un elemento. `operator<` compara los IDs.
- `mostrar()`: escribe una representacion legible por consola. No modifica
  el objeto y, por tanto, usa el cualificador `const`.

En C++ dos objetos `a` y `b` son equivalentes para un `std::set` si
`!(a < b) && !(b < a)`. No se necesita un `operator==` para la unicidad.

## Estructuras compartidas acordadas con el equipo

- `map<int, Estudiante> estudiantes`: indice por ID y listado ascendente.
- `set<Asignatura> asignaturas`: asignaturas unicas ordenadas por codigo.
- `map<string, set<int>> matriculas`: por cada asignatura, IDs matriculados.
- `set<string> Estudiante::asignaturas`: indice inverso para consultar las
  asignaturas de un alumno sin recorrer todas las asignaturas.

Estos dos ultimos indices deben actualizarse juntos por `SistemaMatriculas`.
Ejemplo: al matricular al alumno 1 en ED, debe aparecer `1` en
`matriculas["ED"]` y `"ED"` en el estudiante 1. Al borrar un estudiante o
asignatura, hay que limpiar las referencias cruzadas.

## Eficiencia de la parte de Pablo

Si un estudiante tiene `k` asignaturas:

| Operacion | Complejidad esperada en STL ordenada |
| --- | --- |
| `Asignatura::operator<` | O(|codigo|) para comparar cadenas |
| `Estudiante::operator<` | O(1) al comparar dos enteros |
| `anadirAsignatura(codigo)` | O(log(k+1)) comparaciones de cadenas |
| `quitarAsignatura(codigo)` | O(log(k+1)) comparaciones de cadenas |
| `getAsignaturas()` | O(1), devuelve referencia const |
| `Estudiante::mostrar()` | O(k + suma de caracteres impresos) |

Los `set` y `map` estandar se implementan habitualmente mediante arboles
balanceados y garantizan operaciones logaritmicas en numero de comparaciones
para las busquedas e inserciones normales. Como las claves son `string`, el
coste concreto tambien depende de la longitud de las cadenas comparadas.

## Datos de prueba

`data/` contiene 30 estudiantes, 10 asignaturas y matriculas validas, sin
referencias desconocidas ni entradas duplicadas. Los casos incorrectos deben
probarse con operaciones deliberadas o ficheros de pruebas separados; asi no
se rompe la carga normal del sistema. El fichero
`tests/fixtures/matriculas_conflictivas.txt` incluye un duplicado, un ID
inexistente y una asignatura inexistente para discutir el tratamiento de
entradas erroneas con Lucas.

## Verificacion

- `make test`: prueba aislada de las clases y validacion de datos (no requiere
  las clases de otros integrantes).
- `make test-integracion`: prueba el contrato del sistema completo, UNA VEZ
  Lucas termine `SistemaMatriculas.cpp`.
- `make`: compila la aplicacion completa, UNA VEZ Victor aporte las cabeceras
  y la implementacion de los modulos opcionales que incluye `main.cpp`.
- `make doc`: genera HTML con Doxygen cuando se disponga del ejecutable.
- `make clean`: borra los artefactos generados.

## Aspectos pendientes de integracion

Este proyecto se recibe como esqueleto colaborativo; los metodos de
`SistemaMatriculas.cpp` y las opciones de `main.cpp` estan pendientes de las
implementaciones de Lucas y Victor. Los objetos que habian en la carpeta
`build/` del ZIP original no prueban que el codigo fuente actual este completo.
No se han modificado los archivos de codigo propiedad de ellos.

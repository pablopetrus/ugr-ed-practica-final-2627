# Plan y estado de pruebas - Practica final ED

Responsable del plan: Pablo. Actualizado: 06/12/2026.

**Estado:** las pruebas de las clases de Pablo son independientes y se pueden
realizar ya con `make test`. Las pruebas de extremo a extremo dependen de que
Lucas y Victor integren y terminen sus modulos. No se declaran como ejecutadas.

## A. Pruebas realizadas sobre las clases y datos (parte de Pablo)

| Caso | Resultado esperado | Resultado observado |
| --- | --- | --- |
| `Asignatura` constructor/getters | Conserva codigo, nombre y creditos | OK en GitHub Actions (`make test-modelos`) |
| Comparador `Asignatura` | Orden alfabetico por codigo | OK en GitHub Actions (`make test-modelos`) |
| Asignatura repetida en `set` | No inserta dos veces el mismo codigo | OK en GitHub Actions (`make test-modelos`) |
| Busqueda `set<Asignatura>` con constructor de codigo | `find(Asignatura("ED"))` encuentra ED | OK en GitHub Actions (`make test-modelos`) |
| `Estudiante` constructor/getters | Conserva ID y nombre | OK en GitHub Actions (`make test-modelos`) |
| Alta duplicada de asignatura en estudiante | 1a `true`, 2a `false`, una copia | OK en GitHub Actions (`make test-modelos`) |
| Quitar asignatura existente/inexistente | `true` y despues `false` | OK en GitHub Actions (`make test-modelos`) |
| Comparador `Estudiante` | Ordena por ID, no por nombre | OK en GitHub Actions (`make test-modelos`) |
| `mostrar` de ambas clases | Incluye datos basicos en su salida | OK en GitHub Actions (`make test-modelos`) |
| Datos de `data/` | 30 alumnos, 10 asignaturas, claves unicas, matriculas validas | OK en GitHub Actions (`make test-datos`) |

La evidencia publicada corresponde al workflow de GitHub Actions del commit
`d6f21a9` (6 de diciembre de 2026). En la revisión local de esa fecha no se
pudieron ejecutar `g++` ni GNU Make; por tanto, “OK” identifica la ejecución
remota reproducible, no una ejecución local posterior.

## B. Pruebas de integracion pendientes

| # | Caso | Pasos | Resultado esperado | Resultado obtenido |
| --- | --- | --- | --- | --- |
| 1 | Matricula duplicada | `matricular(1,"ED")` dos veces | Primera `true`, segunda `false`, una sola matricula | PENDIENTE: Lucas |
| 2 | Baja con matriculas activas | Matricular alumno 1 en ED y darlo de baja | Ya no aparece en `estudiantes` ni en `matriculas["ED"]` | PENDIENTE: Lucas |
| 3 | Alumno inexistente | `asignaturasDeEstudiante(999)` | `false`, sin crear alumno | PENDIENTE: Lucas |
| 4 | Asignatura inexistente | `estudiantesPorAsignatura("XX")` | `false`, sin crear asignatura | PENDIENTE: Lucas |
| 5 | Alta de ID repetido | `altaEstudiante(1,...)` dos veces | Segunda llamada `false` | PENDIENTE: Lucas |
| 6 | Asignatura duplicada por codigo | Crear ED dos veces con distinto nombre | Segunda llamada `false` | PENDIENTE: Lucas |
| 7 | Eliminar asignatura con alumnos | `eliminarAsignatura("ED")` | Se elimina de catalogo y de cada estudiante | PENDIENTE: Lucas |
| 8 | Listar ordenado | Dar de alta 2 y 1 y listar | IDs 1, 2 | PENDIENTE: Lucas |
| 9 | Entradas invalidas en menu | Teclear `abc` y valor fuera de rango | Repite la peticion, no se bloquea | PENDIENTE: Victor |
| 10 | Carga de ficheros normales | Cargar los tres ficheros `data/` | 30 alumnos, 10 asignaturas, matriculas coherentes | PENDIENTE: Lucas |
| 11 | Dataset conflictivo (opcional) | Cargar `tests/fixtures/matriculas_conflictivas.txt` | Detectar duplicado e ID/codigo inexistente segun politica acordada | PENDIENTE: acordar y probar |

Se facilita `tests/test_integracion.cpp` para comprobar los casos de Lucas
cuando implemente su modulo. La prueba del menu (Victor) es manual.

**Importante:** en el `practica_final.zip` original faltan cabeceras y
fuentes opcionales incluidas por `main.cpp` (`Estadisticas.h`, etc.); la
compilacion del programa final sigue pendiente de la reunion de las partes.
No es una incidencia de los TDA de Pablo.

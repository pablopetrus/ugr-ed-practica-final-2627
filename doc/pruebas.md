# Casos de prueba (RESPONSABLE: Pablo)

| # | Caso | Pasos | Resultado esperado | Resultado obtenido |
|---|------|-------|--------------------|--------------------|
| 1 | Matricular a un alumno ya matriculado | matricular(1,"ED") dos veces | 2ª devuelve false, aviso en menú | |
| 2 | Baja de un alumno con matrículas | matricular(1,"ED"), bajaEstudiante(1) | Desaparece de estudiantes y de ED | |
| 3 | Consultar alumno inexistente | asignaturasDeEstudiante(999) | false, aviso | |
| 4 | Consultar asignatura inexistente | estudiantesPorAsignatura("XX") | false, aviso | |
| 5 | Alta con id repetido | altaEstudiante(1,...) dos veces | 2ª false | |
| 6 | Crear asignatura duplicada | crearAsignatura(ED) dos veces | 2ª false | |
| 7 | Eliminar asignatura con alumnos | eliminarAsignatura("ED") | Se borra de los alumnos también | |
| 8 | Listado ordenado | listarEstudiantes() | Ordenado por id | |
| 9 | Entrada no numérica en el menú | escribir "abc" | Pide de nuevo, no se cuelga | |

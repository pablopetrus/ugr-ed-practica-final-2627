# Decisiones técnicas y comprobaciones · Práctica final ED

**Fecha de revisión:** 6 de diciembre de 2026  
**Alcance:** parte de Pablo y contratos acordados. Este documento registra decisiones y justificaciones verificables; no reproduce deliberaciones privadas ni presenta hipótesis como hechos.

## Problema que resuelve el sistema

Gestionar estudiantes, asignaturas y matrículas sin duplicar registros, pudiendo buscarlos y listarlos de manera eficiente. La base obligatoria se define en el guion oficial de la UGR para 2026/27: usar `set` para conjuntos únicos, `map` para asociaciones por clave y analizar complejidades.

## Decisión 1: identidad de las entidades

- **Estudiante:** su ID entero define la identidad y el orden (`operator<` compara `id`). El nombre es descriptivo y puede repetirse.
- **Asignatura:** el código textual define identidad y orden (`operator<` compara `codigo`). El nombre y los créditos no definen duplicidad.
- En `std::set<T>`, dos objetos se consideran equivalentes si ni `a < b` ni `b < a`. Un cambio en los campos no identificadores no debería crear otra identidad.

**Alternativa descartada:** comparar por nombre. Los nombres pueden repetirse o cambiar y entonces se perdería la garantía de unicidad que exige el guion.

**Prueba reproducible:** `make test-modelos` comprueba comparadores, búsqueda por código, rechazo de duplicados, getters, `mostrar`, alta y baja de asignaturas del alumno.

## Decisión 2: contenedores básicos

- `std::map<int, Estudiante>`: localización de estudiante por ID y recorrido ascendente por clave.
- `std::set<Asignatura>`: catálogo ordenado por código, sin duplicados.
- `std::map<std::string, std::set<int>>`: de cada asignatura al conjunto de IDs de matriculados, sin duplicados.
- `Estudiante::set<string>`: permite consultar rápidamente las materias de un estudiante.

**Trade-off:** existen datos de matrícula en dos direcciones. Facilita consultas, pero exige mantener ambos índices sincronizados. El módulo `SistemaMatriculas` deberá validar entidades existentes y actualizar ambas vistas coherentemente; esto sigue pendiente de implementar y probar en esta versión.

**Alternativas:** `vector` permitiría iterar, pero las búsquedas y el control de duplicados sin índice adicional podrían llegar a O(n); `unordered_map` ofrece búsquedas promedio O(1), pero no orden por clave y no sustituye al uso obligatorio de `map`.

## Decisión 3: estructura del código

Se mantienen `include/` para interfaces, `src/` para implementaciones, `data/` para datos ficticios, `tests/` para verificaciones y `doc/` para documentación. `build/` se genera localmente y no se versiona ni se entrega.

**Por qué:** separar contratos, implementación y datos permite desarrollar por partes y compilar tests aunque el sistema principal todavía esté incompleto. Mantener la interfaz acordada reduce conflictos al integrar.

## Decisión 4: datos de prueba

Se prepararon **30 estudiantes, 10 asignaturas y 61 matrículas** válidas; el validador comprueba conteos, duplicados y referencias conocidas. Las entradas erróneas viven **separadas** en `tests/fixtures/matriculas_conflictivas.txt`, para no bloquear la carga normal del sistema.

**Comprobación:** `make test-datos` (Python 3).

## Decisión 5: qué se ha probado y qué no

**Verificación de publicación (6 de diciembre de 2026):** `python tests/validar_datos.py` pasó: 30 estudiantes, 10 asignaturas y 61 matrículas. En el entorno local no están instalados `g++` ni GNU Make, por lo que `make test-modelos`, la compilación C++ y `make test-integracion` no se pudieron ejecutar aquí. El workflow de GitHub ejecuta `make test` en Ubuntu; su resultado debe comprobarse por separado. La afirmación anterior de que `make test` pasó corresponde a una preparación previa documentada, no a una ejecución local de esta revisión.

**No verificado como completo:** compilación de toda la aplicación, menú, carga, borrados en cascada, módulos opcionales, tests de integración y salida Doxygen. Faltan implementaciones de Lucas y Víctor en el ZIP recibido; no es correcto declarar esos tests como superados.

## Eficiencia (número de comparaciones)

| Operación | Coste |
| --- | --- |
| Buscar/inserción en `std::set` | O(log n) comparaciones, para `n` elementos |
| Buscar/inserción en `std::map` | O(log n) comparaciones, para `n` claves |
| Insertar/borrar asignatura en el `set` de un alumno | O(log k) comparaciones, para `k` asignaturas |
| Listar todos los elementos de un contenedor ordenado | O(n) visitas más coste de impresión |

Si la clave es `std::string`, cada comparación puede costar hasta O(longitud de la cadena); no debe confundirse número de comparaciones con coste total.

## Reparto e integración

Pablo: clases base, datos, Makefile, Doxygen y pruebas. Lucas: `SistemaMatriculas`, carga y módulos asignados en `readme.txt`. Víctor: interfaz y menú, con módulos asignados en `readme.txt`. El historial recibido acredita la preparación de la parte de Pablo y el esqueleto; no permite atribuir implementaciones futuras de Lucas o Víctor. Cada integrante revisará su atribución antes de la entrega.

## Herramientas de IA, atribución y verificación

- **Claude:** el `readme.txt` del esqueleto original ya declara que se usó para preparar estructura e interfaces (afirmación heredada de ese fichero, que deberá confirmar el equipo).
- **ChatGPT:** apoyo para planificar la forma de trabajar.
- **NotebookLM:** repaso de conceptos y preparación de un briefing de funciones.
- **Codex (modelo 6 Sol, modo alto):** ejecución asistida de partes del proyecto. El historial Git y los resultados de las pruebas delimitan lo entregado; esta declaración no adjudica trabajo pendiente a Lucas o Víctor.
- **Autoría y responsabilidad:** la solución debe ser revisada, ejecutada y defendida por el equipo. Las pruebas que no se han realizado se declaran pendientes. Cada integrante añadirá las herramientas que utilizó realmente en sus módulos.

## Decisiones aún abiertas del equipo

1. Acordar cómo deshacer matrículas si ocurre un fallo intermedio al actualizar índices.
2. Integrar las fuentes de `ListaEspera`, `Estadisticas`, `Expedientes`, `Historial` y sus cabeceras, sin sobrescribir trabajo ajeno.
3. Verificar la política de errores en lectura de datos: rechazar, omitir o registrar inconsistencias.
4. Ejecutar integración completa y documentar resultados observados.
5. Completar nombres y descripción de participación real en `readme.txt`; empaquetar el `.tgz` final y reservar defensa en PRADO.

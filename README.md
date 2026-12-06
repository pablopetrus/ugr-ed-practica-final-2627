# Práctica final · Estructuras de Datos · UGR 2026/27

**Proyecto:** sistema de gestión de matrículas universitarias en C++17.

> **Estado del repositorio:** parte de Pablo preparada y probada de forma aislada. **No es una entrega final**: faltan integrar las partes de Lucas y Víctor y probar el programa completo.

## Qué hace

El programa debe dar de alta/baja estudiantes, crear/eliminar asignaturas y gestionar matrículas sin duplicados. Para ello, el guion exige contenedores `std::set` y `std::map`, una explicación de su eficiencia, un menú, control de errores, datos de prueba y documentación.

## Equipo y módulos

| Área | Responsable acordado | Estado en esta versión |
| --- | --- | --- |
| `Estudiante`, `Asignatura`, `data/`, pruebas, Makefile, Doxyfile | Pablo Contreras | Implementado; tests aislados OK |
| `SistemaMatriculas`, carga, eficiencia y `ListaEspera` | Lucas | Esqueleto `TODO`; falta integrar |
| Menú (`main.cpp`), `Estadisticas`, `Expedientes`, `Historial` | Víctor | Menú esqueleto; faltan fuentes de módulos opcionales |
| Integración, documentación final y defensa | Equipo completo | Pendiente |

## Cómo comprobar lo que sí funciona

Requisitos: `g++` con C++17, GNU Make y Python 3.

```bash
make test            # pruebas independientes de las clases y los datos
make test-modelos    # clases Estudiante/Asignatura
make test-datos      # integridad de los ficheros de entrada
```

**`make` y `make run` siguen pendientes de integración**: faltan fuentes de otros integrantes y código de `SistemaMatriculas`. Tras integrar, ejecutar `make clean && make`, `make test-integracion` y una prueba manual del menú. `make doc` requiere Doxygen instalado.

## Compilación y ejecución final

Cuando estén integradas las partes pendientes, ejecutar `make clean && make` y `make run` desde la raíz. El binario previsto es `build/bin/matriculas`. En esta revisión no se ha compilado el programa completo: `main.cpp` incluye cabeceras que aún no existen y `SistemaMatriculas.cpp` mantiene métodos `TODO`.

## Documentación útil

- [`doc/DECISIONES_TECNICAS.md`](doc/DECISIONES_TECNICAS.md): qué decidimos, por qué, alternativas y comprobaciones.
- [`doc/COLABORACION_GIT.md`](doc/COLABORACION_GIT.md): cómo hacer commits y pull requests sin pisarnos el trabajo.
- [`doc/arquitectura.md`](doc/arquitectura.md): clases, índices, invariantes y eficiencia.
- [`doc/pruebas.md`](doc/pruebas.md): pruebas ejecutadas y pendientes.
- [`doc/guia_pablo_para_defensa.md`](doc/guia_pablo_para_defensa.md): explicación progresiva para estudiar.
- [`readme.txt`](readme.txt): **documento de entrega exigido por PRADO**, con reparto, estado y declaración de uso de IA (revisar antes de entregar).

## Entrega a PRADO

El guion exige entregar **`practicafinal.tgz`**, sin ejecutables ni objetos, y documentar el uso de LLM. Cuando la integración esté completa y se hayan actualizado los nombres y los resultados de pruebas:

```bash
make clean
make test
make
make test-integracion
make tgz
```

`make tgz` crea `../practicafinal.tgz` **sin incluir `.git` ni metadatos de GitHub**.

## Uso de IA

El esqueleto original conserva su declaración previa sobre Claude. Para el trabajo descrito aquí se declara ChatGPT para planificar la forma de trabajar; NotebookLM para repasar conceptos y redactar un briefing de funciones; y Codex con el modelo 6 Sol en modo alto para ejecutar partes del proyecto. El alcance concreto y las comprobaciones figuran en `readme.txt`. Cada integrante debe confirmar su propia declaración antes de la entrega.

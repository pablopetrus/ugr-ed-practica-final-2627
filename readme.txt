PRÁCTICA FINAL ED - SISTEMA DE GESTIÓN DE MATRÍCULAS
Grupo: Lucas Aguayo Moreno, Victor ..., Pablo ...

COMPILAR Y EJECUTAR (Ubuntu, g++)
  make          -> compila; todo lo generado va a build/ (ejecutable: build/bin/matriculas)
  make run      -> compila y ejecuta con los ficheros de data/
  make doc      -> genera la documentación Doxygen en build/doc/html (sudo apt install doxygen)
  make release  -> compila optimizado (-O2) para medir tiempos
  make clean    -> borra build/ entero
  make tgz      -> limpia y crea ../practicafinal.tgz

1. QUÉ SE HA HECHO Y CÓMO (incluyendo referencias)
   ...

2. PARTICIPACIÓN DE CADA MIEMBRO
   - Lucas: SistemaMatriculas, carga de ficheros, análisis de eficiencia, módulo ListaEspera
   - Victor: menú interactivo y control de errores, módulos Estadisticas, Expedientes, Historial
   - Pablo: clases Estudiante y Asignatura, ficheros de datos, Makefile/Doxyfile, pruebas
   - Todos: integración y pruebas finales

3. QUÉ NO FUNCIONA
   ...

4. USO DE LLM
   - Claude: generó el esqueleto inicial del proyecto (estructura de carpetas,
     cabeceras .h con la interfaz acordada, ficheros .cpp vacíos, Makefile,
     Doxyfile y plantillas de doc/). Justificación: ...
   - (cada miembro añade aquí dónde y para qué lo ha usado)

PRACTICA FINAL ED - SISTEMA DE GESTION DE MATRICULAS
Estado de este paquete: PARTE DE PABLO PREPARADA PARA INTEGRACION.
NO ES TODAVIA LA ENTREGA FINAL DEL EQUIPO.

Equipo (confirmar nombre completo de todos antes de enviar):
- Lucas Aguayo Moreno
- Victor [completar apellidos]
- Pablo Contreras Perez

ESTRUCTURA
  include/       clases y contratos .h
  src/           implementaciones .cpp
  data/          datos ficticios para pruebas
  tests/         pruebas y casos conflictivos
  doc/           arquitectura, plan de pruebas y eficiencia (esta ultima por Lucas)
  build/         generados: no se incluyen en la entrega

COMPILAR / VERIFICAR (Ubuntu, g++)
  make test          -> pruebas de clases de Pablo + datos (se puede ejecutar ya)
  make test-modelos  -> comprueba Estudiante y Asignatura de forma aislada
  make test-datos    -> comprueba la integridad de los ficheros
  make               -> compila el sistema completo (PENDIENTE de Lucas y Victor)
  make run           -> ejecuta el menu (PENDIENTE de integracion)
  make test-integracion -> comprueba SistemaMatriculas (PENDIENTE de Lucas)
  make doc           -> documentacion Doxygen HTML (requiere doxygen instalado)
  make clean         -> borra compilados
  make tgz           -> genera ../practicafinal.tgz (solo usar con proyecto ya integrado)

1. QUE SE HA HECHO Y COMO
  Pablo:
  - Implementados Estudiante y Asignatura: constructores, getters, mostrar,
    comparadores por identificador y operaciones de set sin duplicados.
  - Datos: 30 estudiantes, 10 asignaturas y matriculas ficticias coherentes.
  - Revisados Makefile y Doxyfile y añadidos comandos de prueba independientes.
  - Preparado plan de pruebas, pruebas unitarias, validacion de datos y un
    test de integracion para usar cuando el proyecto del equipo este unido.
  - En doc/arquitectura.md figura el criterio de orden, las estructuras
    usadas, las invariantes y el coste de las operaciones de Pablo.
  Referencias:
  - Guion "Practica Final: Sistema de gestion de matriculas universitarias",
    DECSAI, Universidad de Granada, curso 2026/27.
  - Biblioteca estandar de C++ (std::set, std::map, std::string).
  - Documentacion Doxygen (https://www.doxygen.nl/).

2. REPARTO DE TRABAJO / ESTADO
  Lucas: SistemaMatriculas, carga de ficheros, eficiencia, ListaEspera.
         PENDIENTE en el esqueleto recibido.
  Victor: main/menu, control de errores, Estadisticas, Expedientes, Historial.
          PENDIENTE en el esqueleto recibido.
  Pablo: modelos, datos, Makefile, Doxyfile y pruebas - PREPARADO.
  Todos: integracion, verificacion final y defensa - PENDIENTE.

3. QUE NO FUNCIONA (EN ESTE PAQUETE)
  - SistemaMatriculas.cpp sigue con metodos TODO que devuelven false.
  - main.cpp necesita cabeceras opcionales de Victor que aun no estan.
  - Por lo anterior NO se afirma que el menu ni el sistema integrado compilen.
  - No se ha generado HTML con Doxygen en este entorno si el ejecutable
    no esta instalado. El Doxyfile queda preparado para hacerlo.

4. USO DE MODELOS DE LENGUAJE (LLM) - TRANSPARENCIA OBLIGATORIA
  - Claude: se uso previamente para crear el esqueleto del proyecto, segun
    la informacion incluida en el readme original del equipo: carpetas,
    cabeceras, .cpp con TODO, Makefile, Doxyfile y plantillas.
  - ChatGPT: apoyo para planificar la forma de trabajar.
  - NotebookLM: repaso de conceptos y redaccion de un briefing de las
    funciones previstas.
  - Codex (modelo 6 Sol, modo alto): ejecucion asistida de partes del
    proyecto. El alcance se comprueba en el historial y en el codigo;
    esta declaracion no atribuye a IA el trabajo pendiente de Lucas o Victor.
  - Verificacion actual: `make test` superado en GitHub Actions para modelos
    y datos. Compilacion completa e integracion pendientes.
  - Cada miembro debe completar el uso de IA en su propia parte y revisar
    esta descripcion antes de la entrega.

ANTES DE ENTREGAR
  1. Integrar implementaciones de Lucas y Victor sin perder esta version.
  2. Ejecutar `make clean && make`, `make test`, `make test-integracion`,
     `make doc` (si doxygen esta instalado) y probar el menu manualmente.
  3. Completar nombres, responsabilidades reales y estado de incidencias.
  4. Ejecutar `make tgz` para generar ../practicafinal.tgz desde el
     directorio `practica_final` ya completo.
  5. Confirmar fecha de PRADO, registrar el equipo y reservar defensa.

CONTROL DE VERSIONES (FUERA DEL FORMATO DE PRADO)
  - Las decisiones de diseno, alternativas, pruebas y estado pendiente se
    registran en doc/DECISIONES_TECNICAS.md.
  - El procedimiento acordado para Git/GitHub esta en doc/COLABORACION_GIT.md.
  - El repositorio se preparo localmente con commits; no afirmar que existe
    un remoto hasta que se conecte y publique en GitHub.

# Tu parte de la práctica final de ED, explicada desde lo básico

**Lee esto después de tener integrados los archivos.** No hace falta memorizar
cada línea; hay que entender las reglas que protegen los datos.

## 1. ¿Qué construimos?

Un sistema de matrículas universitarias. Un estudiante tiene un ID y puede
matricularse en varias asignaturas; una asignatura tiene un código y puede tener
muchos estudiantes. No queremos repetir alumnos, materias ni matrículas.

Tres capas:

1. `Estudiante`: almacena la información de *un alumno*.
2. `Asignatura`: almacena la información de *una materia*.
3. `SistemaMatriculas`: relaciona a todos los alumnos con todas las materias.
   Este módulo corresponde a Lucas y está aún sin implementar en el ZIP base.

Tu parte son las dos primeras clases, los ejemplos, la compilación, la
configuración de documentación y el plan de pruebas.

## 2. ¿Qué significa `.h` y `.cpp`?

- Un `.h` cuenta qué ofrece una clase: su interfaz. Por ejemplo,
  `bool anadirAsignatura(const string& codigo);` anuncia una operación.
- Un `.cpp` contiene cómo funciona esa operación. Puedes cambiar la
  implementación conservando esa interfaz, y las otras partes del proyecto
  no deberían tener que reescribirse.

`private` protege el estado interno. `public` presenta operaciones para usarlo.
Esto se llama encapsulación. Un `getter` es un método para consultar un dato.

`const` al final de un método indica que no cambia el objeto. Un getter debe
poder llamarse incluso sobre un objeto que no se puede modificar.

## 3. ¿Por qué usamos `set`?

Un `set` guarda elementos **únicos** y ordenados según un criterio de
comparación. Por ejemplo:

```cpp
std::set<std::string> codigos;
codigos.insert("ED");
codigos.insert("ED");
// codigos.size() sigue siendo 1
```

En `Estudiante` cada alumno tiene `set<string> asignaturas`. Por eso no puede
aparecer ED dos veces dentro del mismo alumno.

`insert` devuelve un par: el segundo componente (`.second`) es `true` si se
introdujo un elemento nuevo; `false` si ya existía. Esa es exactamente nuestra
implementación de `anadirAsignatura`.

`erase(codigo)` devuelve cuántos elementos borró. Como un set no permite
repetidos, el resultado será 0 o 1. Por eso `erase(codigo) != 0` devuelve
`true` si se pudo desmatricular esa asignatura.

## 4. ¿Qué coño es `operator<` y por qué importa?

Es cómo decides qué objeto va antes que otro cuando se ordena.

En `Asignatura` comparamos **solo el código**, no el título ni los créditos:

```cpp
bool Asignatura::operator<(const Asignatura& otra) const {
    return codigo < otra.codigo;
}
```

Esto significa que `ED;Estructuras de Datos;6` y `ED;Otro nombre;12`
son la **misma clave** para el set, porque ninguno es menor que el otro.
Así se impiden asignaturas repetidas por código.

En `Estudiante` comparamos únicamente el ID por el mismo motivo.

Si alguien te pregunta por qué no ordenar por nombre, la respuesta es:
**el nombre no identifica de manera única** una asignatura o un estudiante.
Puedes renombrarlos sin cambiar su identidad.

## 5. ¿Para qué sirve `map` si yo no lo he programado?

`map<clave, valor>` permite acceder a información mediante una clave.

El diseño acordado tiene:

```cpp
std::map<int, Estudiante> estudiantes;
std::set<Asignatura> asignaturas;
std::map<std::string, std::set<int>> matriculas;
```

La última línea significa: para el código `"ED"`, almacena el conjunto de IDs
matriculados. Es un mapa donde cada valor es un set.

**Ojo con la consistencia**: hay dos formas de mirar una misma matrícula:

- `estudiantes[1].getAsignaturas()` contiene `"ED"`.
- `matriculas["ED"]` contiene `1`.

Las dos han de cambiar juntas cuando el alumno se matricula o se da de baja.
Eso es responsabilidad de `SistemaMatriculas` (Lucas).

En un `map`, `operator[]` con clave inexistente puede crear una entrada nueva.
Cuando solo quieras consultar, normalmente es más seguro usar `find` o `at`
según cómo quieras tratar los errores.

## 6. ¿Qué es eficiencia en este proyecto?

Sin índices, para encontrar un alumno podrías recorrer miles de elementos.
Con un `map` ordenado las búsquedas cuestan `O(log n)` comparaciones.
En un `set` ordenado, insertar o localizar códigos cuesta `O(log k)`
comparaciones, siendo `k` el número de elementos del conjunto. Para claves
`string`, cada comparación tiene un coste adicional según su longitud.

Esto no significa que la aplicación sea mágica ni infinitamente rápida:
modificar dos índices añade trabajo, y borrar un alumno con varias matrículas
obliga a actualizar todas esas relaciones.

## 7. Cómo probarlo de verdad

Desde la carpeta del proyecto:

```bash
make test
```

Lo que comprueba ahora mismo:

- Las clases se compilan sin depender del trabajo de Lucas o Víctor.
- El comparador ordena por ID/código y evita repetidos.
- `anadirAsignatura` y `quitarAsignatura` respetan los booleanos.
- La función `mostrar` imprime campos relevantes.
- Los 30 alumnos, 10 materias y 61 relaciones de los ficheros son coherentes.

Cuando lleguen los archivos de tus compañeros:

```bash
make clean
make
make test-integracion
make run
make doc
```

Si falta Doxygen, habrá que instalarlo en el ordenador donde se genere la
documentación. `make` completo todavía falla en el proyecto compartido
porque faltan cabeceras opcionales de Víctor. El código de Lucas sigue TODO.

## 8. Preguntas típicas en la defensa

**¿Qué es una clase?** Un tipo que agrupa datos y operaciones sobre esos datos.

**¿Cuál es tu criterio de ordenación?** ID para Estudiante y código para
Asignatura. Son identificadores estables y únicos.

**¿Por qué `set` en las matrículas de un alumno?** Evita duplicados de manera
natural y permite inserción y búsqueda eficientes.

**¿Qué devuelve `insert(...).second`?** Si el elemento se insertó por primera
vez (`true`) o ya estaba (`false`).

**¿Qué devuelve `erase(clave)`?** El número de elementos eliminados, 0 o 1
en un `set`.

**¿Por qué `getAsignaturas()` devuelve una referencia constante?** Para no
copiar todo el conjunto y, al mismo tiempo, impedir que otra clase lo
modifique saltándose las operaciones previstas.

**¿Qué es una matrícula inconsistente?** Por ejemplo, que el alumno 1 tenga
"ED" en su set pero no figure en el set de matriculados de ED.

**¿Qué tiene que pasar al dar de baja un alumno?** Desaparecer del mapa de
estudiantes y de las listas de matriculados en todas sus asignaturas.

**¿Cómo declarar el apoyo de IA?** Explica con precisión el uso de ChatGPT
para planificar, NotebookLM para repasar conceptos y preparar un briefing de
funciones, y Codex (modelo 6 Sol, modo alto) para ejecutar partes. Distingue
lo que consta en el repositorio de lo que aún deben integrar los compañeros;
revisa y comprende el código que vayas a defender.


## 9. La idea importante

La clave no es recordar sintaxis, sino entender **invariantes**: reglas que
siempre deben cumplirse. Ejemplos: no puede haber dos alumnos con un mismo ID,
una asignatura no aparece dos veces por su código, y los dos índices de
matriculación deben contar la misma historia.

Ese es el aprendizaje reutilizable para productos y startups: escoger
estructuras y asegurar que la información no se contradiga.

# Colaboración Git sin complicarnos

**Objetivo:** que Pablo, Lucas y Víctor no se pisen los ficheros y podamos ver quién cambió qué. No hace falta montar una infraestructura compleja.

## Acceso inicial

El repositorio privado del equipo es `pablopetrus/ugr-ed-practica-final-2627`. Pablo debe invitar a Lucas y Víctor desde **Settings → Collaborators**, usando sus usuarios de GitHub cuando se conozcan. Cada uno acepta la invitación antes de clonar.

## Repositorio y ramas

- Crear **repositorio privado** en GitHub. `main` refleja el estado integrado revisado, no significa que la aplicación ya funcione.
- Cada integrante trabaja en una rama corta para un cambio concreto, por ejemplo `lucas-sistema`, `victor-menu` o `pablo-pruebas`.
- Nunca subir `build/`, ejecutables, archivos `.o`, carpetas de editor ni claves privadas.

## Comandos diarios

```bash
git clone https://github.com/pablopetrus/ugr-ed-practica-final-2627.git
cd practica_final
git switch -c lucas-sistema
# editar los archivos de tu parte
git status
git add src/SistemaMatriculas.cpp include/SistemaMatriculas.h
git commit -m "feat: implementar altas, bajas y matriculas"
git push -u origin lucas-sistema
```

Abrir un **Pull Request** de la rama hacia `main`. Otro compañero revisa antes de unirlo. Para nuevos cambios, traer `main` actualizado antes de empezar otra rama.

Para trabajar en `main` sin rama separada cuando solo sea un arreglo coordinado y pequeño, como mínimo acordarlo en el grupo antes de cambiar archivos compartidos.

## Antes de aceptar una aportación

1. Leer el cambio y comprobar que no rompe los contratos de `include/`.
2. Ejecutar `make test` (tests de modelos y datos).
3. Si toca `SistemaMatriculas`, ejecutar `make test-integracion` una vez implementado.
4. Si toca el menú, ejecutar `make` y `make run` una vez estén todos los módulos.
5. Actualizar `doc/pruebas.md` y `readme.txt` al cambiar responsabilidades, resultados o uso de IA.

La acción automática de GitHub ejecuta **solo `make test`**, porque el proyecto completo **todavía no está integrado**. Un check verde no significa que todas las funciones finales pasen.

## Commits y coordinación

Haced commits pequeños y descriptivos: `feat: cargar estudiantes desde fichero`, `test: rechazar matricula duplicada`, `fix: limpiar referencias al borrar asignatura`. Mejor un cambio entendible que un commit gigante de tres personas.

## Preparar PRADO

El archivo `practicafinal.tgz` debe producirse al final con `make tgz` y debe excluir `.git` y `.github/`. **No es lo mismo un commit en GitHub que la entrega obligatoria por PRADO.**

#!/usr/bin/env python3
"""Validacion basica de los datos de ejemplo, independiente del cargador C++."""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def lineas(nombre, columnas):
    archivo = ROOT / "data" / nombre
    resultado = []
    for numero, raw in enumerate(archivo.read_text(encoding="utf-8").splitlines(), 1):
        linea = raw.strip()
        if not linea or linea.startswith("#"):
            continue
        campos = [valor.strip() for valor in linea.split(";")]
        assert len(campos) == columnas and all(campos), f"{nombre}:{numero}: formato incorrecto"
        resultado.append(campos)
    return resultado


def main():
    alumnos = lineas("estudiantes.txt", 2)
    materias = lineas("asignaturas.txt", 3)
    matriculas = lineas("matriculas.txt", 2)
    ids = {int(i) for i, _ in alumnos}
    codigos = {codigo for codigo, _, _ in materias}
    assert len(alumnos) == 30 and len(ids) == len(alumnos), "IDs repetidos o cantidad de alumnos incorrecta"
    assert len(materias) == 10 and len(codigos) == len(materias), "Codigos repetidos o cantidad de asignaturas incorrecta"
    assert all(int(i) > 0 for i, _ in alumnos), "ID de estudiante no positivo"
    assert all(int(creditos) > 0 for _, _, creditos in materias), "Creditos no positivos"
    pares = [(int(i), codigo) for i, codigo in matriculas]
    assert len(pares) == len(set(pares)), "Matriculas duplicadas"
    assert all(i in ids and c in codigos for i, c in pares), "Matricula con estudiante/asignatura desconocidos"
    print(f"OK: datos validos: {len(alumnos)} estudiantes, {len(materias)} asignaturas, {len(pares)} matriculas.")


if __name__ == "__main__":
    main()

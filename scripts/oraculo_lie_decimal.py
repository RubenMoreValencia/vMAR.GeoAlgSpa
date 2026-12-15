from decimal import Decimal as D, getcontext
from pathlib import Path
import csv
import math
import sys

from vmar_geoalgspa import GeoAlgSpa, GeometryError

getcontext().prec = 60

destino = Path(sys.argv[1])
motor = GeoAlgSpa()

def ceros(n, m):
    return [[D(0) for _ in range(m)] for _ in range(n)]

def identidad(n):
    return [
        [D(int(i == j)) for j in range(n)]
        for i in range(n)
    ]

def producto(a, b):
    return [
        [
            sum(
                (a[i][k] * b[k][j] for k in range(len(b))),
                D(0)
            )
            for j in range(len(b[0]))
        ]
        for i in range(len(a))
    ]

def resta(a, b):
    return [
        [x - y for x, y in zip(fa, fb)]
        for fa, fb in zip(a, b)
    ]

def hat(grupo, x):

    if grupo == "so2":
        w = x[0]
        return [[D(0), -w], [w, D(0)]]

    if grupo == "so3":
        a, b, c = x
        return [
            [D(0), -c, b],
            [c, D(0), -a],
            [-b, a, D(0)],
        ]

    if grupo == "se2":
        w, vx, vy = x
        return [
            [D(0), -w, vx],
            [w, D(0), vy],
            [D(0), D(0), D(0)],
        ]

    if grupo == "se3":
        a, b, c, vx, vy, vz = x
        return [
            [D(0), -c, b, vx],
            [c, D(0), -a, vy],
            [-b, a, D(0), vz],
            [D(0), D(0), D(0), D(0)],
        ]

    raise ValueError(grupo)

def vee(grupo, a):

    if grupo == "so2":
        return [a[1][0]]

    if grupo == "so3":
        return [a[2][1], a[0][2], a[1][0]]

    if grupo == "se2":
        return [a[1][0], a[0][2], a[1][2]]

    if grupo == "se3":
        return [
            a[2][1], a[0][2], a[1][0],
            a[0][3], a[1][3], a[2][3],
        ]

    raise ValueError(grupo)

def adjunto_independiente(grupo, x):

    n = len(x)
    h = hat(grupo, x)
    columnas = []

    for j in range(n):
        base = [D(int(i == j)) for i in range(n)]
        e = hat(grupo, base)

        conmutador = resta(
            producto(h, e),
            producto(e, h)
        )

        columnas.append(vee(grupo, conmutador))

    return [
        [columnas[j][i] for j in range(n)]
        for i in range(n)
    ]

def jacobiano_decimal(grupo, valores, derecha):

    x = [D(str(v)) for v in valores]
    a = adjunto_independiente(grupo, x)

    if derecha:
        a = [[-v for v in fila] for fila in a]

    n = len(x)
    termino = identidad(n)
    resultado = identidad(n)

    for k in range(1, 151):

        siguiente = producto(termino, a)
        divisor = D(k + 1)

        termino = [
            [v / divisor for v in fila]
            for fila in siguiente
        ]

        for i in range(n):
            for j in range(n):
                resultado[i][j] += termino[i][j]

        magnitud = max(
            abs(v)
            for fila in termino
            for v in fila
        )

        if magnitud < D("1e-48"):
            break
    else:
        raise ArithmeticError("La serie decimal no convergió.")

    return [
        float(resultado[i][j])
        for i in range(n)
        for j in range(n)
    ]

bases = {
    "so2": (0.35,),
    "so3": (0.20, -0.30, 0.40),
    "se2": (0.30, 1.20, -0.70),
    "se3": (0.20, -0.30, 0.40, 1.10, -0.60, 0.80),
}

casos = []

for grupo, base in bases.items():

    n = len(base)

    casos.extend([
        (grupo, "cero", (0.0,) * n),
        (grupo, "pequeno", tuple(v * 1e-8 for v in base)),
        (grupo, "general", base),
        (grupo, "negativo", tuple(-v for v in base)),
    ])

    for nombre, angulo in [
        ("cerca_pi", math.pi - 1e-8),
        ("cerca_2pi", 2 * math.pi - 1e-8),
        ("negativo_2pi", -(2 * math.pi - 1e-8)),
    ]:
        x = list(base)
        x[0] = angulo
        if grupo in ("so3", "se3"):
            x[1] = 0.0
            x[2] = 0.0
        casos.append((grupo, nombre, tuple(x)))

casos.extend([
    ("se2", "traslacion", (0.0, 3.0, -2.0)),
    ("se3", "traslacion", (0.0, 0.0, 0.0, 3.0, -2.0, 1.0)),
    ("se3", "eje_y", (0.0, 2.0, 0.0, 1.0, 2.0, -3.0)),
    ("se3", "eje_z", (0.0, 0.0, -1.5, -2.0, 1.0, 3.0)),
])

tolerancia = 5e-12
filas = []

for grupo, nombre, x in casos:

    for derecha in (False, True):

        lado = "derecha" if derecha else "izquierda"

        referencia = jacobiano_decimal(grupo, x, derecha)

        anterior = motor.lie(
            grupo + ("_jr" if derecha else "_jl"),
            x
        )

        nuevo = motor.lie_jacobian_h(
            grupo, x, right=derecha
        )

        assert len(referencia) == len(anterior) == len(nuevo)

        assert all(
            math.isfinite(v)
            for v in (*referencia, *anterior, *nuevo)
        )

        error_b = max(
            abs(a - r)
            for a, r in zip(anterior, referencia)
        )

        error_h = max(
            abs(a - r)
            for a, r in zip(nuevo, referencia)
        )

        estado = (
            "PASS"
            if max(error_b, error_h) <= tolerancia
            else "FAIL"
        )

        filas.append({
            "grupo": grupo,
            "caso": nombre,
            "lado": lado,
            "error_B": error_b,
            "error_H": error_h,
            "estado": estado,
        })

with (destino / "comparacion_oraculo_decimal.csv").open(
    "w", newline="", encoding="utf-8"
) as archivo:

    escritor = csv.DictWriter(
        archivo, fieldnames=list(filas[0])
    )

    escritor.writeheader()
    escritor.writerows(filas)

aprobados = sum(f["estado"] == "PASS" for f in filas)

print("Casos evaluados:", len(filas))
print("PASS:", aprobados)
print("FAIL:", len(filas) - aprobados)
print("Error máximo B:", format(max(f["error_B"] for f in filas), ".16e"))
print("Error máximo H:", format(max(f["error_H"] for f in filas), ".16e"))
print("Tolerancia:", tolerancia)

if aprobados != len(filas):
    print("\nCasos que requieren revisión")
    for fila in filas:
        if fila["estado"] == "FAIL":
            print(fila)
    raise SystemExit(1)

print("\n=== ORACULO MATEMATICO PASS ===")

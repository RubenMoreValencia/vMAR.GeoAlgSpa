# Protocolo de validación GEO-E01–E03

## Diseño reproducible

- Semilla 74103; 256 escenarios nominales con NumPy RNG y 128 escenarios binarios de exponentes dispersos con `random.Random` independiente. Casos adversos explícitos adicionales: cero, subnormales, DBL_MAX, cancelación de productos, corte de fase, ángulos próximos a 0/pi, reflexión y error de rango.
- Tolerancias declaradas antes de generar el banco en `tests/oracle_fundamentals.py`: `|resultado-referencia| <= 3e-12 + 3e-12*|referencia|` en escala nominal. Fixtures de frontera escalados tienen límites específicos 2e-15 o 3e-15. El código no aumenta la tolerancia después de evaluar un caso.
- Wedge2, cross3 y Hamilton crudo: oráculo de racionales exactos `Fraction.from_float`, conversión final a binary64 y comparación de bits IEEE; si el resultado exacto redondeado es no representable, se exige RANGE y no se contabiliza como éxito numérico. Se prueban fallos atómicos por C23 y capacidades de la API plana en `geo_fundamentals.c`.
- NumPy para álgebra vectorial/tensorial, `cmath` para fase y composición SO2, SciPy `Rotation` para orientaciones SO3/cuaterniones; no se usan como motores operacionales. Se comparan rotaciones y reconstrucciones en vez de imponer signo arbitrario del cuaternión o eje en pi.
- GEO-E01: vectores, productos, ángulos, proyecciones, tensores y cambios de base; GEO-E02: SO2, matrices, fase, composición, inversión y acción; GEO-E03: Hamilton, inversa/conjugación, orientación, conversiones, SO3 y diagnóstico. Cada solicitud de comparación se registra como una comparación; varias pueden pertenecer al mismo escenario. No confundir comparaciones con escenarios estadísticamente independientes.
- Regresión histórica B: 308 escenarios `tests/oracle_scipy.py`, más pruebas C23 `geo_contracts`, `geo_random` y ejemplo anterior. No es el banco final GEO-E04–E08.
- CTest Release y Debug con ASan/UBSan en ambos motores compilados desde fuentes verificadas. Consumidor C23 independiente usa únicamente headers y targets instalados. Python se instala en directorio aislado y verifica los 37 IDs; pruebas R preparadas (pendientes en este entorno).
- Rendimiento: microbenchmark C23 `benchmarks/bench_fundamentals.c`, 5 repeticiones de 20.000 llamadas por operación, entradas nominales constantes, tiempo CPU `clock()`; min/mediana/max, sin afirmar aceleración universal. La medición de proceso incluye librerías, loader y demás memoria; no equivale a workspace por llamada.

`evidence/` contiene salidas reales de ejecución Linux. El script de reproducción escribe logs fuera de la distribución sellada. Las incidencias de rango esperadas se informan, no se ocultan. Los contratos no se extienden a situaciones no ensayadas.

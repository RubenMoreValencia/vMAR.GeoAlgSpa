# Resultados de ejecución — MP-F3-A 0.2.0

Entorno Linux x86_64, Clang 17, CMake 3.31.6, Python 3.13.5, NumPy 2.3.5, SciPy 1.17.0. Dependencia externa NumAlg 1.2.0 compilada sin modificación desde los 26 archivos de construcción verificados contra la revisión Git publicada.

| Control | Resultado |
|---|---|
| Fuente NumAlg | 26/26 blobs coincidentes |
| Manifiesto y copia del candidato base 0.1.0 | 44/44 |
| CTest Release | 5/5 PASS |
| CTest ASan + UBSan en ambos motores | 5/5 PASS |
| Comprobaciones específicas de fundamentos | 274 por perfil |
| Consumidor C23 instalado independiente | 1/1 PASS |
| Símbolos `vmar_geo_` exportados | 51 |
| Python instalado | 14/14, incluidos fixtures de los 37 IDs A |
| Catálogo R | 37/37 cotejo estático; runtime NO EJECUTADO |
| GEO-E01–E03 | 10.420/10.420 resultados conforme a contrato |
| Regresión SciPy histórica SO3/SE3 | 308/308 escenarios |
| R CMD check y macOS | NO EJECUTADOS |

## Contrastes científicos

El banco nuevo contiene 256 escenarios nominales y 128 de exponentes dispersos, más fixtures adversos explícitos. 9.260 comparaciones numéricas nominales/frontera, 993 solicitudes exactas exitosas (2.559 componentes iguales bit a bit) y 167 rechazos RANGE esperados; total 10.420. Los rechazos esperados no son soluciones numéricas exitosas. Son operaciones comparadas, no 10.420 escenarios independientes. Máximo error absoluto entre las comparaciones nominales/frontera: 1,3322676295501878e−15 (acción de cuaternión); no es una cota universal.

| Operación | Comparaciones crudas exactas exitosas | Rechazos RANGE esperados |
|---|---:|---:|
| `wedge2` | 361 | 27 |
| `cross3` | 330 | 58 |
| `hamilton` | 302 | 82 |

La regresión histórica reproduce errores máximos 7,77e−16 en SO3, 3,43e−14 en SE3, 3,44e−14 en exp/log SE3 y 4,44e−16 en adjunto. Es regresión del subconjunto anterior, no cierre B.

## Microbenchmark C23

Mediana de cinco repeticiones de 20.000 llamadas por operación, entradas nominales; CPU `clock()`, no Python. Sin comparación contra un motor externo como baseline de rendimiento.

| Operación | Mediana (µs/llamada) |
|---|---:|
| `unit3` | 1.028 |
| `cross3` | 0.540 |
| `so2_compose` | 1.946 |
| `hamilton` | 0.739 |
| `quat_compose` | 4.167 |
| `reframe3` | 5.821 |
| `so3_diagnostics` | 2.270 |

RSS máximo del proceso benchmark en esta ejecución: 1.052 KiB (`/usr/bin/time -v`); incluye cargador y bibliotecas, no mide exclusivamente memoria de GeoAlgSpa. No hay asignación dinámica propia en la ruta A.

## Evidencia y decisión

Los logs, JSON y CSV están en `evidence/`. El oráculo exacto y los contrastes externos no operan como motores. R no está instalado en el entorno de ejecución; código, NAMESPACE, Rd y testthat se prepararon, con script de regeneración roxygen2 y R CMD check. Reproducción macOS y recuperación literal SPEC-01 pendientes. No se ha autorizado ni efectuado publicación.

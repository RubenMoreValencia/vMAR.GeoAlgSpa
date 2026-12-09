# MP-F3-D — Resultados de ejecución real Linux

Clang 17; ver environment.log. NumAlg fuente lock 26/26; CTest Release 8/8 y ASan/UBSan 8/8, ambas bibliotecas instrumentadas. 98 comprobaciones D nativas por perfil. Consumidor C23 instalado 1/1. Python instalado 25/25. Preservación API: 82/82; 98 símbolos totales, 16 nuevos (12 matemáticos, 4 transporte).

## Oráculo independiente

| Banco | Comparaciones | Máximo absoluto (unidades heterogéneas) |
|---|---:|---:|
| GEO-E11 | 1536 | 1.136868e-12 |
| GEO-E12 | 208 | 2.943739e-14 |
| GEO-E13 | 1920 | 1.633632e-09 |
| GEO-E14 | 864 | 1.798561e-14 |

Total D: 4528 comparaciones numéricas + 5 rechazos esperados, 29/29 operaciones, 96 escenarios aleatorios más fixtures. El máximo E13 incluye error de aproximación de diferencias finitas, no sólo del motor. Tolerancias por operación en el protocolo.

| Comparación | Error máximo |
|---|---:|
| E13_point_jac_0 | 4.440892e-16 |
| E13_point_jac_1 | 4.440892e-16 |
| E13_AD_6_0 | 1.776357e-15 |
| E13_AD_6_1 | 1.776357e-15 |
| E13_point_fd_0 | 1.633632e-09 |
| E13_point_fd_1 | 1.526413e-09 |
| E14_so3 | 6.661338e-16 |
| E14_se3 | 1.554312e-14 |
| E11_lines3 | 7.105427e-15 |
| E11_segment_distance3 | 2.109424e-14 |

## Regresiones acumulativas

A: 10.420; B: 4.752; C: 1.540 (incluyen rechazos contractuales de sus respectivos protocolos); histórico: 308. Se ejecutaron nuevamente desde el Python instalado, además del banco D. No se contabilizan como escenarios independientes.

## Benchmark inicial D

| Operación | Direcciones | Iteraciones | ns/llamada |
|---|---:|---:|---:|
| project_line3 | 0 | 20000 | 3494.230 |
| point_tangents | 1 | 2000 | 9958.927 |
| point_tangents | 3 | 2000 | 17710.630 |
| point_tangents | 6 | 2000 | 29704.481 |
| point_tangents | 16 | 2000 | 67503.214 |

Una única medición en Linux; no constituye comparación de rendimiento entre motores. R/macOS 0.5.0, R CMD check, oráculo R y publicación no ejecutados. Catálogos R cotejados estáticamente 29/29, no se presenta como validación del runtime.

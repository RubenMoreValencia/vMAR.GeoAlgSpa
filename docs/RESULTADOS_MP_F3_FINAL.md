# Resultados efectivos MP-F3-Final — 1.0.0

## Reproducción en Linux

Se ejecutó una construcción limpia de NumAlg 1.2.0 (26/26 lock) y GeoAlgSpa 1.0.0. Código de salida 0, 11/11 CTest Release y 11/11 ASan/UBSan, 2/2 consumidores instalados (336 comprobaciones F06/F10 en el nuevo consumidor), 29/29 pruebas Python instalado. 107/107 símbolos exportados y 123/123 contratos FFI cotejados con E, 14/14 archivos fuente matemáticos idénticos. Dos binarios consumidores compilados contra E 0.6.0 ejecutados primero con E y luego con el soname de 1.0.0, verificado por ldd; 2/2 PASS. No se altera NumAlg. Rscript no disponible aquí; el log R_check.log dice no ejecutado. Las evidencias de E macOS/R aportadas por el investigador (4231/4231, Status OK) son históricas y se mantienen separadas.

## Oráculos independientes y regresión

| Banco | Registros según protocolo |
|---|---:|
| A | 10420 |
| B | 4752 |
| C | 1540 |
| D | 4533 |
| E | 2310 |
| Histórico | 308 |
| Final | 269 |
| Total | 24132 |

Recuentos de comparaciones/rechazos según cada protocolo; no número de escenarios estadísticamente independientes. F01–F06: 265 comparaciones y cuatro rechazos (estado 6 para dominio J >2π; masa negativa; dos kinks); máximos siguientes de `oracle_final.json`.

| Prueba | Error máximo |
|---|---:|
| F01_SO3_exp | 7.12127e-16 |
| F01_SO3_log_rotation | 7.12127e-16 |
| F01_SE3_exp | 7.10602e-16 |
| F01_SE3_log_pose | 7.10602e-16 |
| F02_phi1 | 9.36751e-16 |
| F03_inertia_scaled | 2.22045e-16 |
| F03_check | 0 |
| F03_energy_scaled | 7.10543e-15 |
| F04_condition | 1.35525e-20 |
| F05_segment_region | 0 |
| F05_collapsed | 0 |
| F06_compose | 1.11022e-16 |
| F06_jacobian | 1.77636e-15 |

F02: el Jacobiano en 2π es singular en el caso evaluado; las singular values de la referencia externa se guardan en JSON. No se declara invertibilidad. En F04 se evalúan ambos lados del umbral (evita afirmar clasificación exacta en la frontera redondeada), y F03 usa resultados normalizados por la masa. El protocolo final fue corregido durante desarrollo para respetar el estado 6 documentado; la ejecución final no ocultó fallos.

## Rendimiento B/C (nativo)

Tres repeticiones de 1000 llamadas por operación; mediana de microsegundos por llamada. Las medidas A, D y E se guardan en CSV separados. No son tiempos garantizados, ni mediciones comparativas macOS.

| Operación | Mediana µs |
|---|---:|
| se3_exp | 4.977 |
| se3_log | 8.775 |
| se3_jl | 73.677 |
| motion | 5.104 |
| force | 8.048 |
| inertia | 1.322 |
| inertia_reframe | 22.152 |
| energy | 3.498 |
| power | 0.552 |

## Reproducción pendiente

Ejecutar `reference/run_in_RStudio_MP_F3_Final.R`: oráculos C+D+E (4231 filas) y Final (265 comparaciones y 4 rechazos), total previsto 4500 filas; R CMD check sin manual PDF. La prueba binaria E→Final se reproduce si se indica el directorio E sellado; se ejecutó en Linux, no se presupone su resultado en macOS. No publicar una aprobación macOS Final que aún no se ha obtenido. SPEC-01 literal no recuperado; la correspondencia reconstruida requiere ratificación antes de proclamar cumplimiento textual completo.

El cuaderno `examples/GeoAlgSpa_1_0.ipynb` se ejecutó con nbclient, el wrapper Python instalado y el motor C23 1.0.0: cinco celdas de código completadas. Es un ejemplo determinista de consumo, no un incremento del recuento de oráculos.

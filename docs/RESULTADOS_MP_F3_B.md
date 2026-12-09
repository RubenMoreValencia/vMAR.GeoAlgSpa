# Resultados MP-F3-B · 0.3.0 candidato

Ejecución Linux real desde fuente NumAlg bloqueada 26/26, Clang 17, Python 3.13.5, NumPy 2.3.5, SciPy 1.17.0. Todos los registros se encuentran en `evidence/`; la distribución 0.2.0 conserva sus resultados en `historical/0.2.0/`.

| Gate | Resultado |
|---|---|
| NumAlg lock | 26/26 PASS |
| CTest Release | 6/6 PASS |
| CTest ASan/UBSan ambas bibliotecas | 6/6 PASS |
| Fundamentos A | 274 comprobaciones por perfil |
| Lie B | 346 comprobaciones por perfil |
| Regresión C23 aleatoria | 300 configuraciones por perfil, error máximo 8.8817841970012523e-16 |
| Consumidor C23 externo instalado | 1/1 PASS (incluye SE2 y J) |
| Python instalado | 20/20 PASS |
| Símbolos públicos | 68; 51/51 previos preservados, 17 añadidos |
| GEO-E01–03 | 10420/10420 (993 reducciones exactas exitosas, 2559 componentes bit a bit, 167 rechazos de rango esperados) |
| Regresión histórica SciPy | 308/308 PASS |
| GEO-E04–08 | 4752/4752 comparaciones de arreglos; 256 escenarios de carta + 12 no principales |
| Catálogo R B | 40/40 nombres y tamaños contrastados estáticamente |
| R CMD check | NO EJECUTADO |
| macOS B | NO EJECUTADO; script incorpora preflight Python y objetivo uniforme de compilación |

## GEO-E04–08

| Experimento | Comparaciones | Error absoluto máximo | Error escalado máximo |
|---|---:|---:|---:|
| E04 invariantes | 512 | 9.992007221626409e-16 | 4.996003610813204e-16 |
| E05 exp/log/hat/vee | 1284 | 1.8096635301390052e-14 | 9.46009055643741e-15 |
| E06 grupo rígido | 384 | 1.3322676295501878e-15 | 4.522166270016539e-16 |
| E07 marcos/acción | 512 | 8.881784197001252e-16 | 3.793462849649883e-16 |
| E08 Ad/ad/J y derivadas | 2060 | 1.0380585280245214e-14 | 7.0705149062326595e-15 |

Los máximos son errores del banco, no garantías para todo el dominio. E08 incluye 12 rechazos de Jacobianos fuera de carta esperados. No se suman los perfiles Release y sanitizers como observaciones nuevas. En los 308 escenarios históricos reaplicados, máximo error absoluto SE3 vs SciPy 2.6645352591003757e-15; reconstrucción exp(log) 8.326672684688674e-16. El banco histórico se conserva para comparar versiones. No se declara una mejora universal de precisión ni rendimiento. Se repite benchmark A; no se ha medido un banco de rendimiento B específico, previsto para evaluación posterior.

## Dictamen

Candidato funcional A+B en Linux, no cierre formal de B. R y macOS B pendientes, SPEC-01 original literal no recuperada. MP-F3-C abordará álgebra espacial, transformaciones duales de fuerza/inercia y conservación de potencia. No publicado. Se conserva NumAlg 1.2.0.

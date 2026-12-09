# Resultados reales MP-F3-C — 0.4.0 candidato

Linux: script integral ejecutado con RUN_R=0. NumAlg source lock 26/26; Release 7/7; ASan/UBSan 7/7 (ambos motores); consumidor C23 externo instalado 1/1, incluye verificación espacial de potencia 56; Python instalado 22/22. 68 símbolos B preservados de 68; 82 actuales. Regresión A: 274 comprobaciones nativas, 10.420 contrastes; B: 346 comprobaciones nativas, 4.752 contrastes; 300 configuraciones aleatorias y banco histórico de 308 escenarios. Oráculo espacial independiente NumPy/SciPy: 128 escenarios (semilla 4309), 1536 contrastes de arreglos, 4 rechazos esperados (masa nula/negativa, tensor viola triángulo y tensor negativo), total 1540. Tolerancias atol=rtol=1e-11, definidas en el script de prueba. Resultados en `evidence/oracle_spatial.json` y logs asociados.

| Contraste | Error absoluto máximo |
|---|---:|
| movimiento | 8.8818e-16 |
| fuerza | 4.4409e-15 |
| potencia | 3.5527e-15 |
| producto movimiento | 8.8818e-16 |
| producto fuerza | 1.7764e-15 |
| construcción inercia | 1.4211e-14 |
| cambio de marco inercia | 8.5265e-14 |
| diagnóstico inercia (valor 1) | 0 |
| cantidad de movimiento | 2.8422e-14 |
| energía | 5.6843e-14 |
| invariancia energía | 5.6843e-14 |
| covarianza cantidad de movimiento | 6.3949e-14 |

No se confunden contrastes por arreglo con escenarios independientes. El banco nominal no certifica casos extremos o degeneración general. No se ha medido benchmark específico C; `benchmark_native.csv` corresponde al banco A histórico repetido. No hay ejecución R ni macOS aquí. R01/R02 implementadas y revisadas estáticamente, no aprobadas; el gate R sigue exigiendo Status: OK. El oráculo R directo está preparado para 64 escenarios y 768 contrastes; resultados aún no disponibles. SPEC-01 original completo pendiente. Las correcciones acumulativas no modifican algoritmos A/B. No hay publicación remota.

# Revisión del bloque A y condiciones de aceptación

| Revisión | Resultado comprobado o límite |
|---|---|
| R01 — Recuperación | 26/26 blobs de construcción NumAlg; base Geo 44/44; D04, D06 y documento maestro consultados. SPEC-01 literal pendiente. |
| R02 — Matemática | Contrato por operación, separaciones Hamilton/composición, unidades y convenciones CT05–CT06, dominio de ángulos, reflejos, tensores euclidianos. |
| R03 — Algorítmica | Reducciones exactas reutilizadas; normalización escalada; producto SO2 por API estructurada; diagnósticos explícitos. No se afirma óptimo universal. |
| R04 — Computacional | 5/5 Release y 5/5 ASan/UBSan instrumentando ambos motores; 274 comprobaciones específicas por perfil. |
| R05 — Científica | GEO-E01–03: 10.420 comparaciones, incluidas 167 negativas esperadas; 308 escenarios históricos reproducidos. |
| R06 — Interoperabilidad | Consumidor C23 instalado 1/1 y Python 14/14, 37 IDs; catálogo R 37/37 por cotejo estático. R runtime y R CMD check no ejecutados. |
| R07 — Rendimiento | Microbenchmark nativo, 7 operaciones, 5×20.000 llamadas por operación; RSS del proceso y tiempos registrados. |
| R08 — Regresión | Capacidades y transporte histórico preservados; banco 308 escenarios y suites anteriores ejecutados. |
| R09 — Distribución | Fuentes, documentación ES/EN, CMake, paquete R/Python, evidencias y manifiesto SHA-256. No se empaquetan binarios Linux ni una copia de NumAlg. |

## G0–G4, estado por alcance

- **G0:** recuperación operacional de fuentes, propiedad y licencia en el alcance A; SPEC-01 literal sigue pendiente. No se declara aprobación documental total.
- **G1:** contrato y API candidata disponibles. Convenciones CT05–CT06 recuperadas; umbrales y decisiones especializadas de A pendientes de aceptación por el investigador.
- **G2:** oráculos analíticos e independientes ejecutados en Linux, tolerancias declaradas en los bancos. Se conservan los rechazos de rango.
- **G3:** compilación, pruebas, sanitizadores en ambos motores e instalación externa Linux completadas; macOS/AppleClang y otras plataformas no ejecutadas.
- **G4:** regresión y Python instalado completados; documentación y pruebas R preparadas, ejecución real y aprobación pendiente. ABI experimental, no publicación remota.

**Dictamen:** implementación funcional A disponible para reproducción y revisión; no se declara cierre aprobado de MP-F3-A ni de la biblioteca completa. Continuar MP-F3-B tras validar este candidato en el entorno del investigador. No reconstruir etapas previas.

# Continuidad del Plan Maestro — MP-F3-A

La secuencia rectora conserva MP-F0–F14. El bloque A pertenece a MP-F3 y no reabre NumAlg ni etapas anteriores. Se parte de `vMAR.GeoAlgSpa` 0.1.0, cuyo manifiesto y copia local se contrastaron 44/44. Se actualiza el candidato a 0.2.0 (no publicación). Se eliminó el cuaderno Colab del producto operacional por no ser requisito de A; se mantienen ejemplos nativos C23/R/Python. Los informes históricos quedan en `historical/0.1.0/`.

## Organización funcional acordada en la conversación

| Bloque | Responsabilidad | Estado de esta entrega |
|---|---|---|
| A | Fundamentos, vectores, tensores, SO2, cuaterniones, orientación SO3, diagnósticos | Implementado y contrastado en Linux; reproducción macOS y aceptación pendientes |
| B | Grupos SO/SE, Lie, exp/log, marcos, adjuntos, Jacobianos | Conserva 9 operaciones preliminares históricas; SE2 y cierre B pendientes |
| C | Velocidades, fuerzas/momentos, inercias, dualidad de potencia | Pendiente |
| D | Primitivas, distancias, intersecciones, interpolación y sensibilidad geométrica | Pendiente |
| E | API/ABI/FFI estables, integración y paridad C23/R/Python | Interfaces candidatas preparadas; no cerrar E anticipadamente |
| Final | Versión 1.0.0, aceptación integral y publicación autorizada | Pendiente |

## Próxima ejecución tras revisar A

MP-F3-B reutiliza `skew3`, `unskew3`, SO2, SO3, cuaterniones y las primitivas NumAlg verificadas. Se recupera SPEC-01 literal si está disponible; se define SE2 con marcos explícitos, los mapas hat/vee, ramas de exp/log, Jacobianos de Lie izquierdo/derecho y sus inversos, adjuntos de SO/SE, y el banco GEO-E04–E08. Deben revisarse los coeficientes de Lie del prototipo histórico cerca de cero, pi y ángulos extremos antes de estabilizar esas funciones. No se inicia CinEstArt antes del alcance F3 que requiera. C-019–C-021 y C-022–C-023 continúan en C y D respectivamente.

Los nombres A–E, el número de versión 0.2.0 y la API específica son decisiones operacionales propuestas, no actos históricos del Plan Maestro. No se ha efectuado ninguna escritura en GitHub.

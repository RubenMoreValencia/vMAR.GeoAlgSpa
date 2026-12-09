# Acta técnica de cierre MP-F3 — vMAR.GeoAlgSpa 1.0.0

**Fecha:** 08/12/2026 (Perú) · **Investigador:** Rubén Alexander More Valencia · **Estado:** candidato de publicación, pendiente de ratificación del investigador.

## Alcance y decisiones

MP-F3 A–E se conserva acumulativamente. E 0.6.0 superó los gates macOS/RStudio informados por el investigador, incluidos 4231/4231 contrastes y R CMD check Status OK. Final 1.0.0 agrega pruebas y contratos, preserva el motor (14/14 archivos src idénticos), 107 símbolos y 123 FFI. Mantener ABI epoch 0 y protocolos 10000 para compatibilidad. No modificar NumAlg ni iniciar CinEstArt. La especificación integral de este cierre documenta el alcance implementado; no afirma recuperar el texto literal SPEC-01. Véase SPEC_GeoAlgSpa_1.0.0.md y TRAZABILIDAD_MP_F3.csv.

| Gate | Evidencia | Estado Final |
|---|---|---|
| G0 | Plan Maestro, fuentes, MIT, lock NumAlg, manifiesto E y trazabilidad | Recuperado con salvedad SPEC-01 literal |
| G1 | Especificación integral, API/ABI, dominios, invariantes y responsabilidades | Documentado |
| G2 | 24 132 registros acumulativos de oráculos (269 nuevos, incl. 4 rechazos); F10 336 comprobaciones nativas | PASS Linux; R Final preparado |
| G3 | Release 11/11, ASan/UBSan 11/11, 2/2 consumidores instalados, 2/2 replay E→Final | PASS Linux |
| G4 | Python 29/29, regresión, R roxygen2/NAMESPACE/Rd/testthat, guía GitHub, trazabilidad, manifiesto | Linux PASS no-R; reproducción Final macOS/R y autorización pendientes |

## Aceptación que debe registrar el investigador

- [ ] Verificar SHA256SUMS de la carpeta recibida.
- [ ] Ejecutar el script Final en macOS/RStudio con NumAlg 1.2.0.
- [ ] Confirmar código 0, CTest Release/sanitizers, consumidor, Python/oráculos, R CMD check Status: OK sin manual PDF, 4500/4500 filas R (incluye 4 rechazos).
- [ ] Revisar el replay ABI E→Final si se dispone de la fuente E y las evidencias de rendimiento de macOS.
- [ ] Ratificar la correspondencia reconstruida y/o recuperar SPEC-01 original, sin atribuirle texto no disponible.
- [ ] Aprobar explícitamente la publicación 1.0.0, ejecutar commit y push en GitHub Desktop; crear tag/release v1.0.0 tras aceptación.

Sólo después de esa aceptación iniciar MP-F4. No hay publicación remota efectuada por esta entrega. No se fabrican firmas ni se declaran resultados R/macOS de 1.0.0 antes de ejecutarlos.

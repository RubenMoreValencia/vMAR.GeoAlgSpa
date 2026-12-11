# Acta de preparación para publicación — vMAR.GeoAlgSpa 1.1.0

**Ficha:** GEO-H02 · preparación MP-F5 antes de CtrlMov MP-F6  
**Versión base:** 1.0.0, commit `1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`  
**Dependencia fijada:** vMAR.NumAlg 1.2.0, commit `695af3e311f42e9b931d9541d01bc447bd61f5cf`  
**Dictamen:** preparada para publicación manual por el autor, con aceptación funcional y directiva documentadas.

## Reconciliación con la Directiva DEH

| Disposición | Aplicación en 1.1.0 | Estado |
|---|---|---|
| La extensión debe responder a una necesidad del consumidor futuro. | GEO-H02 empaqueta el error corporal `Log(T_ref⁻¹ T_actual)` y el diferencial del log para linealizar tareas geométricas de pose en CtrlMov. | Cumplida |
| Preservar los contratos existentes y mantener responsabilidad geométrica en GeoAlgSpa. | A–E, 107 símbolos previos, 123 operaciones previas y ABI epoch 0 preservados. Se añaden dos símbolos de interfaz y protocolo F; el control sigue fuera de esta biblioteca. | Cumplida |
| No ampliar límites sin evidencia de consumidor. | No se cambia el límite de 16 factores. GEO-H03 permanece condicionado y fuera de alcance. | Cumplida |
| Mantener revisiones proveedor/consumidor explícitas. | NumAlg queda fijado a 1.2.0; no se migran pins de CinEstArt, DinDifMBody ni otros consumidores. | Cumplida |
| Reconciliar la evidencia macOS/R de GeoAlgSpa 1.0.0 no registrada en README. | Los registros Final 1.0.0 indican que R/macOS no se ejecutó en ese cierre; los resultados macOS/R de 0.6.0 permanecen como antecedente histórico y no se atribuyen a 1.0.0. La versión 1.1.0 sí pasó `R CMD check --no-manual` y su suite `testthat` completa en macOS, incluida la regresión de A–E y los wrappers F. Esto acepta la combinación 1.1.0 sin certificar retroactivamente 1.0.0. | Reconciliada para 1.1.0 |
| Registrar decisión y evidencia, dejando la publicación al autor. | Resultados de Release, ASan/UBSan, consumidor instalado, API/ABI, R, Python y SHA-256 descritos en este expediente y `RESULTADOS_GEO_H02.md`. | Cumplida; publicación manual |

La referencia histórica a SPEC-01 literal no recuperada sigue expresamente como limitación del cierre 1.0.0. No se presenta cumplimiento textual no verificado ni se amplía el alcance de GEO-H02 por esa limitación.

## Aceptación registrada

- macOS: CTest Release 12/12; ASan/UBSan 12/12; consumidor instalado 2/2.
- API/ABI: 113/113 símbolos; formas A–E 123/123 y F 2/2.
- R: `R CMD check --no-manual`, `Status: OK`; `testthat` PASS.
- Python: 33/33 PASS, código de salida 0.
- Integridad de entrega: Todos los hashes del paquete formal verificados tras extraerlo; ZIP íntegro.

Los resultados macOS anteriores fueron comunicados por el investigador desde su equipo y se detallan en `RESULTADOS_GEO_H02.md`. Esta acta organiza esa evidencia; no sustituye los logs originales guardados en la carpeta de validación del investigador.

## Preparación en GitHub Desktop

Usar la carpeta versionada `vMAR.GeoAlgSpa_1.1.0_GEO-H02` como fuente. Copiar su contenido dentro del clon local existente de `RubenMoreValencia/vMAR.GeoAlgSpa`, conservando la carpeta `.git` del clon. En GitHub Desktop, comprobar que el repositorio y la rama destino sean los correctos, revisar los archivos modificados y confirmar que no entren resultados temporales ni cambios ajenos. El `SHA256SUMS` incluido debe validarse después de copiar.

Propuesta de mensaje de commit: `Release vMAR.GeoAlgSpa 1.1.0 — GEO-H02`  
Etiqueta: `v1.1.0`  
Título de GitHub Release: `vMAR.GeoAlgSpa 1.1.0 — GEO-H02`

La publicación remota ocurre cuando el autor confirme y ejecute el commit/push en GitHub Desktop. Esta acta no afirma que el repositorio remoto ya haya cambiado.

# Registro de validación — GEO-H02

**Fecha de aceptación macOS comunicada:** 11/12/2026 (Perú)  
**Base:** vMAR.GeoAlgSpa 1.1.0; vMAR.NumAlg 1.2.0, revisión `695af3e311f42e9b931d9541d01bc447bd61f5cf`  
**Entorno informado:** macOS Sequoia 15.7.9, Apple Clang 17, R 4.6.0 y Python del entorno `vmar-geo`  
**Estado:** gates funcionales completados PASS según salidas compartidas por el investigador; el paquete formal y su manifiesto SHA-256 fueron verificados. La publicación remota queda a cargo del autor.

## Aceptación en macOS

- Dependencias y lock de fuente NumAlg: `deps` PASS al apuntar `NUMALG_SOURCE` al clon exacto de NumAlg 1.2.0. La copia de trabajo NumAlg más reciente no coincidía en tres de los 26 archivos del lock; se preservó y se creó un clon separado fijado al commit indicado.
- Nativo Release: CTest 12/12 PASS.
- Nativo ASan/UBSan: CTest 12/12 PASS.
- Consumidor instalado: CTest 2/2 PASS (`installed_external` y `installed_mpf4_preflight`).
- API/ABI: 113/113 símbolos; formas A–E 123/123 y F 2/2 PASS.
- R/RStudio: `R CMD check --no-manual`, `Status: OK`; `testthat` pasó. El runner finalizó `GEO-H02 RSTUDIO PASS`.
- Python: 33/33 pruebas PASS; runner finalizó `GEO-H02 PYTHON PASS`, código de salida 0.

La primera ejecución de R había fallado porque `test-final.R` aún esperaba la versión 1.0.0; también reportó documentación Rd incompleta. Se actualizó la expectativa a 1.1.0, se documentó `geo_catalogo_tarea`, se corrigieron las expresiones Rd y se repitió `R CMD check`, que terminó en `Status: OK` sin warnings, notes ni errores.

## Reconciliación con la Directiva DEH

El expediente histórico de 1.0.0 deja constancia de que el cierre Final macOS/R no se ejecutó en aquel entorno; la evidencia macOS/R de MP-F3-E 0.6.0 (4.231/4.231 contrastes y `R CMD check` OK) se conserva como antecedente separado y no se atribuye a 1.0.0. Para GEO-H02 se ejecutó el paquete completo 1.1.0 en R/RStudio: `R CMD check --no-manual`, todas las pruebas `testthat` heredadas y las pruebas de los wrappers F terminaron en `Status: OK`. Esta prueba directa de la combinación que se acepta reconcilia la condición de la Directiva para 1.1.0; no certifica retroactivamente el artefacto histórico 1.0.0.

## Controles complementarios en Linux

- GCC 14/C23: compilación manual y prueba nativa GEO-H02 Release PASS.
- Regresión nativa manual: 12/12 ejecutables PASS; preflight MP-F4, 336/336 checks.
- Python `unittest`: 33/33 PASS.
- ASan/UBSan focal GEO-H02: PASS con `detect_leaks=0`; LeakSanitizer no opera bajo ptrace en ese entorno.

Estos controles complementarios no reemplazan los resultados macOS informados arriba. La publicación aún requiere auditar el manifiesto SHA-256 y revisar el diff del árbol candidato.

## Registros reproducibles

La secuencia completa, incluidas las rutas macOS y los comandos de cada gate, está en `docs/SECUENCIA_ACEPTACION_1.1.0.md`. La carpeta indicada para la evidencia de aceptación es:

`/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/Validacion_GeoAlgSpa_GEO-H02_1.1.0_20261211`

Para reproducir la integridad del árbol formal, desde la raíz del repositorio ejecutar:

```sh
shasum -a 256 -c SHA256SUMS
```

La comprobación debe mostrar `OK` para cada archivo. Conservar los registros nativos, R y Python junto al expediente de aceptación.

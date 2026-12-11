# Expediente GEO-H02 — vMAR.GeoAlgSpa 1.1.0

**Proyecto:** preparación MP-F5 antes de CtrlMov MP-F6  
**Base:** vMAR.GeoAlgSpa 1.0.0, revisión publicada `1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`  
**Dependencia conservada:** vMAR.NumAlg 1.2.0, revisión `695af3e311f42e9b931d9541d01bc447bd61f5cf`  
**Estado:** gates funcionales aceptados en macOS 15.7.9: Release, ASan/UBSan, consumidor instalado, cotejo API/ABI, R CMD check y Python PASS. La aceptación de los hashes del paquete formal también se verificó; la publicación remota corresponde al autor mediante GitHub Desktop.

## Decisión de alcance

La ficha DEH para GeoAlgSpa prioriza conservar 1.0.0 y permite 1.1.0 si se demuestra necesario GEO-H02 o GEO-H03. GEO-H02 queda justificado: CtrlMov requiere formar un error de tarea de pose en SE(3) y su diferencial para linealizar la relación entre perturbaciones y error. 1.0.0 ofrece por separado `se3_inverse`, `se3_compose`, `se3_log` y `se3_jl/jr`; el consumidor podía componer el valor del error, pero no tenía el operador empaquetado ni la derivada del log como una API de primera clase. Esa brecha obliga al consumidor a repetir secuencias de operaciones y a reconstruir el contrato de trivialización.

GEO-H03 permanece condicionado. La capacidad tipada actual admite hasta 16 factores y la API FFI E tres. No hay en los materiales revisados un consumidor CtrlMov que demuestre exceder 16 factores. Esta entrega no amplía ese límite.

La unidad funcional incorporada contiene dos operaciones C tipadas, dos operaciones en el nuevo transporte F, R/Python wrappers y contratos de dominio. Los protocolos A–E no se modifican. Se conserva el ABI epoch 0 y el lock de fuente NumAlg 1.2.0; no se actualizan dependencias de CinEstArt, DinDifMBody ni otros consumidores.

## Contrato matemático

Las poses se representan como `T_ref` y `T_actual`, ambas `T_AB` entre los mismos marcos destino y origen. El error corporal es

\[
E = T_{ref}^{-1} T_{actual}, \qquad e = \operatorname{Log}(E) \in \mathbb{R}^6,
\]

en el orden angular–lineal `[omega, v]`. Marcos distintos devuelven `VMAR_GEO_ERR_FRAME`; no se reasignan ni se interpretan por proximidad.

`vmar_geo_se3_pose_error(reference, actual, out)` calcula `e` y solo confirma la salida cuando la operación termina con éxito.

`vmar_geo_se3_log_differential(e, right, out)` retorna una matriz 6×6 por filas:

- `right = 0`: `J_l(e)^{-1}`, para la perturbación relativa izquierda `E' = Exp(delta_l) E`.
- `right = 1`: `J_r(e)^{-1}`, para la perturbación relativa derecha `E' = E Exp(delta_r)`.

En ambos casos `de = J^{-1} delta`. Para una perturbación izquierda de `T_actual`, el consumidor debe además transformar la dirección al marco relativo mediante la adjunta correspondiente. La API F usa poses `R[9], p[3], to, from`; `se3_pose_error` recibe una pose por entrada. `se3_log_differential` recibe `e[6]` y en `b[0]` el selector exacto 0 o 1.

El logaritmo conserva la carta principal ya existente. El diferencial acepta norma angular menor que π, rechaza el corte π con estado 4 (`VMAR_GEO_ERR_GEOMETRY`) por no diferenciabilidad y rechaza valores fuera de la carta con estado 6 (`VMAR_GEO_ERR_RANGE`). Cerca de cero se usa la expansión estable del Jacobiano existente y el solve LU de NumAlg. La salida se mantiene sin cambios ante error. No se promete derivada única en el corte ni continuidad global del logaritmo principal.

El cálculo de la matriz diferencial inversa factoriza el Jacobiano 6×6 con LU NumAlg 1.2.0 y resuelve contra la identidad. No se implementa otro solver general ni se altera NumAlg.

## Interfaz pública aditiva

| C tipada | Transporte F | Dimensiones `(a,b,salida)` | Contrato |
|---|---:|---:|---|
| `vmar_geo_se3_pose_error` | F/1 | `(14,14,6)` | `log(T_ref^{-1} T_actual)` |
| `vmar_geo_se3_log_differential` | F/2 | `(6,1,36)` | `J_l^{-1}` o `J_r^{-1}` según selector |

El transporte F usa ABI `10000` como protocolo independiente; no incrementa ni redefine el ABI de A–E. La suma es 113 símbolos C23 (107 anteriores preservados y seis nuevos de API/transporte) y 125 IDs FFI (123 anteriores y dos F nuevos). El lock de 113 símbolos y las 125 operaciones está registrado en `evidence/public_symbols.txt` y `docs/FFI_F_1_0_LOCK.csv`; el cotejo reportado en macOS dio 113/113 símbolos, 123/123 formas A–E y 2/2 formas F.

## Validación y estado de gates

| Gate | Evidencia actual | Estado |
|---|---|---|
| G0 | Fuente oficial GeoAlgSpa 1.0.0, Directiva DEH 1.0 y Plan Maestro consultados; dependencia NumAlg 1.2.0 preservada | Preparado |
| G1 | Contrato C23 y F, marcos, trivialización, corte π y estados documentados | Implementado |
| G2 | Prueba inversa `J·J^{-1}`, comparación direccional centrada y fronteras | PASS en controles GCC y suite macOS |
| G3 | CMake/Clang, CTest Release y ASan/UBSan | PASS: 12/12 en cada perfil |
| G4 | Consumidor instalado, cotejo API/ABI, R CMD check y Python | PASS: consumidor 2/2; símbolos 113/113; A–E 123/123 y F 2/2 formas; R CMD check Status: OK; Python 33/33 |

Los resultados macOS/R fueron comunicados por el investigador a partir de la ejecución del runner en su equipo (macOS Sequoia 15.7.9, Apple Clang 17 y R 4.6.0). El control final de integridad del árbol fuente y la revisión del diff deben completarse antes de preparar la publicación. GEO-H02 supera sus gates técnicos; GEO-H03 permanece condicionado y no forma parte de esta versión.

## Reproducción local disponible

La evidencia y el resultado comunicado por plataforma se registran en `docs/RESULTADOS_GEO_H02.md`; los comandos de reproducción están en `docs/SECUENCIA_ACEPTACION_1.1.0.md`. Antes de publicar, comprobar `shasum -a 256 -c SHA256SUMS`, revisar el diff y conservar la carpeta de evidencia macOS. No actualizar los pins de consumidores en este hito.

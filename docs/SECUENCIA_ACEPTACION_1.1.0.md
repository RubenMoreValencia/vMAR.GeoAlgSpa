# Secuencia de aceptación en macOS — vMAR.GeoAlgSpa 1.1.0 GEO-H02

Esta secuencia sigue el flujo empleado en las implementaciones del proyecto: **CLion/C23 → consumidor instalado → R/RStudio → Python → auditoría**. Usa las carpetas existentes del usuario y deja NumAlg fijado en la revisión 1.2.0. El runner histórico `run_in_RStudio_MP_F3_Final.R` y el script `validar_mpf3final.sh` corresponden a GeoAlgSpa 1.0.0; no usarlos para aceptar esta candidata.

## Rutas de trabajo

- NumAlg 1.2.0 fijado: `/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.NumAlg_1.2.0_geo` (clon separado en `695af3e311f42e9b931d9541d01bc447bd61f5cf`)
- GeoAlgSpa 1.1.0: `/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.GeoAlgSpa` (ya actualizado con el ZIP candidato)
- Validación: `/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/Validacion_GeoAlgSpa_GEO-H02_1.1.0_20261211` (carpeta donde se conservaron las salidas PASS de esta aceptación)

Abre en CLion la carpeta `vMAR.GeoAlgSpa`, que contiene `CMakeLists.txt`, y usa su Terminal integrada. No hace falta editar manualmente Settings de CMake: el runner configura compilador, deployment target, NumAlg, perfiles y consumidor instalado.

## 1. CLion / C23: dependencias y fuente fijada

En la Terminal integrada de CLion, ejecutar:

```sh
export NUMALG_SOURCE="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.NumAlg_1.2.0_geo"
export GEOALGSPA_SOURCE="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.GeoAlgSpa"
export PYTHON="$HOME/.venvs/vmar-geo/bin/python"
export MACOSX_DEPLOYMENT_TARGET="15.7"
export VMAR_GEO_WORK="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/Validacion_GeoAlgSpa_GEO-H02_1.1.0_20261211"
cd "$GEOALGSPA_SOURCE"
bash scripts/validar_geo_h02_1_1_0.sh deps
```

La fase `deps` requiere CMake, Clang/AppleClang C23, Python con `setuptools`, `wheel`, NumPy y SciPy. Comprueba los 26 archivos del lock de NumAlg contra la fuente local; debe indicar NumAlg 1.2.0 y la revisión `695af3e311f42e9b931d9541d01bc447bd61f5cf`. Si la carpeta NumAlg contiene la línea 1.3.0, no continuar: GeoAlgSpa conserva el pin 1.2.0 en este hito.

## 2. Compilación, CTest y consumidor instalado

En la misma Terminal y sesión de CLion:

```sh
bash scripts/validar_geo_h02_1_1_0.sh native
```

El runner construye NumAlg y GeoAlgSpa en perfiles Release y ASan/UBSan, ejecuta CTest (12 pruebas en cada perfil), instala la biblioteca en un prefijo temporal, compila el consumidor externo y coteja API/ABI. Se esperan además `installed_consumer` 2/2, 113/113 símbolos, los 123 contratos A–E preservados y las dos formas F correctas. El cierre de esta fase debe imprimir `GEO-H02 NATIVE PASS` y crear `evidence/native_gates.ok` y `evidence/library_path.txt` dentro de la carpeta de validación.

Si falla cualquier comando o aparece un estado diferente de PASS, detener la secuencia, conservar la evidencia y corregir antes de pasar a RStudio. Para repetir desde cero, usar otra carpeta nueva en `VMAR_GEO_WORK`; no reutilizar cachés CMake.

## 3. R / RStudio con `setwd()`

Después de `NATIVE PASS`, abre RStudio, reinicia la sesión y fija la raíz del repositorio con `setwd()`. Ejecuta en Console:

```r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.GeoAlgSpa")
Sys.setenv(
  NUMALG_SOURCE = "/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.NumAlg",
  GEOALGSPA_SOURCE = "/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.GeoAlgSpa",
  PYTHON = path.expand("~/.venvs/vmar-geo/bin/python"),
  VMAR_GEO_WORK = "/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/Validacion_GeoAlgSpa_GEO-H02_1.1.0_20261211",
  MACOSX_DEPLOYMENT_TARGET = "15.7"
)
source("reference/run_in_RStudio_GEO_H02_1_1_0.R", encoding = "UTF-8")
```

Este runner verifica que `native_gates.ok` exista, carga el dylib instalado por CLion y ejecuta `R CMD build`, `R CMD check --no-manual` y las pruebas `testthat` de la API F. Debe terminar con `GEO-H02 RSTUDIO PASS` y `Status: OK`. La salida queda en `evidence/R_CMD_check_RStudio.log`; los reintentos conservan las salidas anteriores con sufijo temporal. No usar `source("reference/run_in_RStudio_MP-F3_Final.R")`: ese cierre exige la versión del paquete 1.0.0.

## 4. Python

Sólo después de RStudio PASS, vuelve a la Terminal de CLion y vuelve a fijar las rutas de esta sesión antes de ejecutar:

```sh
export NUMALG_SOURCE="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.NumAlg"
export GEOALGSPA_SOURCE="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/vMAR.GeoAlgSpa"
export PYTHON="$HOME/.venvs/vmar-geo/bin/python"
export MACOSX_DEPLOYMENT_TARGET="15.7"
export VMAR_GEO_WORK="/Users/rubenmorevalencia/Desktop/vMAR_Proyecto/Validacion_GeoAlgSpa_GEO-H02_1.1.0_20261211"
cd "$GEOALGSPA_SOURCE"
bash scripts/validar_geo_h02_1_1_0.sh python
```

Debe instalar la interfaz Python contra el dylib candidato y completar `unittest` **33/33 PASS**. La evidencia queda en `evidence/python_unittest.log` y el marcador en `evidence/python_gates.ok`.

## 5. Auditoría del hito

Verifica los resultados en la carpeta de validación:

```sh
find "$VMAR_GEO_WORK/evidence" -maxdepth 1 -type f -print | sort
cat "$VMAR_GEO_WORK/evidence/native_gates.ok"
cat "$VMAR_GEO_WORK/evidence/r_gates.ok"
cat "$VMAR_GEO_WORK/evidence/python_gates.ok"
shasum -a 256 -c SHA256SUMS
```

Revisar además `ctest_release.log`, `ctest_sanitize.log`, `consumer_ctest.log`, `api_abi_candidate.log`, `R_CMD_check_RStudio.log` y `python_unittest.log`. Confirmar en los resultados: error `Log(T_ref^{-1} T_actual)`, marcos coincidentes, inversión de `J_l/J_r`, límites cerca de cero y π, rechazo del corte π, atomicidad de salida y dimensiones F `(14,14,6)` / `(6,1,36)`. No volver a ejecutar toda la validación histórica MP-F3 ni cambiar dependencias de consumidores en este hito.

## 6. Cierre y publicación

Los gates Release, ASan/UBSan, consumidor, API/ABI, R y Python están reportados en PASS. Antes de preparar el commit/tag `v1.1.0`, conservar la carpeta de evidencia, verificar la integridad del árbol fuente y revisar el diff. GEO-H03 permanece condicionado a evidencia de un consumidor que supere 16 factores.

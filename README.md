# vMAR.GeoAlgSpa · 1.0.0 — MP-F3-Final

**Geometría algebraica y espacial nativa · Filosofía DSNeuralRNAS**  
Dr. Rubén Alexander More Valencia · Universidad Nacional de Piura, Perú.

[English](README.en.md) · [Especificación integral](docs/SPEC_GeoAlgSpa_1.0.0.md) · [API/ABI](docs/API_ABI_1.0.0.md) · [Publicación](docs/GUIA_PUBLICACION_GITHUB_DESKTOP.md)

Motor C23 acumulativo A+B+C+D+E. NumAlg 1.2.0 es una dependencia independiente (revisión `695af3e311f42e9b931d9541d01bc447bd61f5cf`). GeoAlgSpa aporta fundamentos geométricos, cuaterniones y rotaciones, SO/SE, Lie, adjuntos, álgebra espacial, geometría diferencial, composición y proximidad. NumAlg aporta álgebra y NA-AD-01; R y Python son consumidores nativos, no motores alternativos. 107 símbolos C23, 123 operaciones FFI (37/40/10/29/7), 14 archivos matemáticos preservados de 0.6.0. API tipada: 1..16 poses y 1..16 tangentes; FFI E: tres poses y tres/seis tangentes. No implementa cinemática articulada, dinámica multicuerpo, predicados exactos ni colisiones continuas.

**Estado de esta entrega:** candidato de publicación 1.0.0. Linux: 11/11 CTest por perfil (Release y ASan/UBSan), 29/29 Python, 2/2 consumidores instalados, 2/2 consumidores E reutilizados sin recompilar, 24 132 registros acumulativos de oráculos, 336 comprobaciones F10. R/macOS 0.6.0 aceptado por el investigador; reproducción Final aún pendiente. SPEC-01 literal no recuperado. Véase el acta de cierre; no se ha publicado remotamente.

## Validación desde RStudio

Descomprimir con raíz `vMAR.GeoAlgSpa`, reiniciar sesión (Session → Restart R), ejecutar en Console:

```r
setwd("~/Downloads/vMAR.GeoAlgSpa")
Sys.unsetenv(c("VMAR_GEO_WORK", "VMAR_GEOALGSPA_LIB", "VMAR_GEO_E_SOURCE"))
Sys.setenv(NUMALG_SOURCE=path.expand("~/Downloads/vMAR.NumAlg"),
           PYTHON=path.expand("~/.venvs/vmar-geo/bin/python"),
           MACOSX_DEPLOYMENT_TARGET="15.7")
source("reference/run_in_RStudio_MP_F3_Final.R")
```

Requiere CMake ≥3.21 con soporte C23, Clang/AppleClang, NumAlg 1.2.0, Python ≥3.10 con setuptools≥77, wheel, numpy y scipy para oráculos; R con roxygen2 y testthat. Crea carpeta hermana `Validacion_GeoAlgSpa_Final_FECHA_HORA`, usa el lock de fuente, compila, valida y consume paquete R temporal sin instalación global ni enmascarar funciones. R CMD check estricto `--no-manual`; HF1 integrado. El runner exige directorio de trabajo nuevo y no reutiliza éxitos anteriores. Si se encuentra fuente E sellada (por defecto Downloads/vMAR.GeoAlgSpa_MP-F3-E_0.6.0), ejecuta el replay ABI, que también se puede configurar con VMAR_GEO_E_SOURCE. Si falta E, registra que el replay no se ejecutó.

## Terminal / CLion

```sh
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export PYTHON="$HOME/.venvs/vmar-geo/bin/python"
export MACOSX_DEPLOYMENT_TARGET=15.7
RUN_R=1 sh scripts/validar_mpf3final.sh
```

`RUN_R=0` (por defecto) valida el motor sin R. Use ruta Python adecuada en Linux. Abra CMakeLists.txt en CLion; si NumAlg está instalado, configure `CMAKE_PREFIX_PATH` a su prefijo. El lock fuente de NumAlg y símbolos AD se comprueban en la reproducción; no se requiere NumPy/SciPy en ejecución matemática del motor. Instale/consuma mediante CMake `vmar::vmar_geoalgspa` y versión exacta 1.0.0, manteniendo NumAlg verificado. Consulte `examples/installed_consumer`.

## Ejemplo R

Después de ejecutar el runner:

```r
P <- unlist(lapply(1:3,function(i) vmar.geoalgspa::geo_lie("se3_exp",c(0,0,0,i*diag(3)[,i]),c(i,i+1))))
x <- c(1,2,3)
vmar.geoalgspa::geo_integracion("chain_apply",P,x) # 2,4,6
matrix(vmar.geoalgspa::geo_integracion("chain_jacobian",P,x),3,byrow=TRUE)
```

## Python

Instalar `bindings/python` (requiere setuptools≥77 y wheel). Establecer `VMAR_GEOALGSPA_LIB` con ruta absoluta del motor instalado (y NumAlg instalado en ubicación accesible al cargador). `from vmar_geoalgspa import GeoAlgSpa`; `GeoAlgSpa().integration(name,a,b=())`. Ejemplos y cuaderno `examples/GeoAlgSpa_1_0.ipynb`. Oráculos independientes no sustituyen C23.

## Especificación y evidencia

- [Especificación integral](docs/SPEC_GeoAlgSpa_1.0.0.md), [catálogo y contratos API/ABI](docs/API_ABI_1.0.0.md), [trazabilidad D04 reconstruida](docs/TRAZABILIDAD_MP_F3.csv), [trazabilidad Final](docs/TRAZABILIDAD_FINAL.csv).
- [Resultados](docs/RESULTADOS_MP_F3_FINAL.md), `evidence/` (registros Final Linux, R no ejecutado); `historical/` (no confundir ejecuciones históricas con Final).
- [Contrato consumidor MP-F4](docs/CONTRATO_CONSUMIDOR_MP_F4.md), [acta de cierre](docs/ACTA_CIERRE_MP_F3.md), [publicación GitHub Desktop](docs/GUIA_PUBLICACION_GITHUB_DESKTOP.md).

Licencia MIT; citar mediante CITATION.cff. No publicar una aceptación formal que no haya sido ejecutada y ratificada por el investigador.

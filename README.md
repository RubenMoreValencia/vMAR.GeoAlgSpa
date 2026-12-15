# vMAR.GeoAlgSpa · candidato 1.2.0 — integración NA-H · base GEO-H02 1.1.0

**Geometría algebraica y espacial nativa · Filosofía DSNeuralRNAS**  
Dr. Rubén Alexander More Valencia · Universidad Nacional de Piura, Perú.

[English](README.en.md) · [Especificación integral](docs/SPEC_GeoAlgSpa_1.0.0.md) · [API/ABI](docs/API_ABI_1.0.0.md) · [Publicación](docs/GUIA_PUBLICACION_GITHUB_DESKTOP.md)

## Candidato de integración 1.2.0 — NumAlg 1.3.0

La rama local `integration/numalg-1.3.0-geoalgspa-1.2.0` incorpora una operación aditiva `geo_lie_jacobian_h` para calcular los Jacobianos izquierdo/derecho de SO(2), SO(3), SE(2) y SE(3) mediante la exponencial matricial NA-H de NumAlg 1.3.0. La traza fija proveedor `vMAR.NumAlg` en `3f358526315363b17569ae3a00ba37a810f92695`; los blobs consumidos se registran en `docs/NUMALG_SOURCE_LOCK.csv`. El cálculo usa memoria de trabajo suministrada por quien llama; no requiere la FFI con `malloc` de NumAlg.

La ruta nueva preserva los símbolos y resultados existentes de B (incluido `geo_lie_jacobian`), agrega un puente G con ABI 10000 y mantiene SOVERSION 0. CMake exige NA-AD-01 más NA-H. Los wrappers R/Python llaman al mismo C23; no implementan el algoritmo matemático. Esta rama es **candidata sin aceptación ejecutada ni publicación**: las validaciones indicadas en `docs/INTEGRACION_NUMALG_1.3.0.md` quedan pendientes. Los resultados históricos de 1.1.0 que siguen abajo corresponden a esa versión, no a este candidato.


Motor C23 acumulativo A+B+C+D+E. NumAlg 1.2.0 es una dependencia independiente (revisión `695af3e311f42e9b931d9541d01bc447bd61f5cf`). GeoAlgSpa aporta fundamentos geométricos, cuaterniones y rotaciones, SO/SE, Lie, adjuntos, álgebra espacial, geometría diferencial, composición y proximidad. NumAlg aporta álgebra y NA-AD-01; R y Python son consumidores nativos, no motores alternativos. La versión publicada 1.0.0 preserva 107 símbolos y 123 operaciones A–E. La candidata 1.1.0 agrega seis símbolos de interfaz y dos operaciones F para GEO-H02, con lo que prevé 113 símbolos y 125 operaciones; conserva A–E, SOVERSION=0 y NumAlg 1.2.0. API tipada: 1..16 poses y 1..16 tangentes; FFI E: tres poses y tres/seis tangentes. No implementa cinemática articulada, dinámica multicuerpo, predicados exactos ni colisiones continuas.

## Preparación de escalabilidad 1.1.0 — GEO-H02

La directiva DEH condiciona una extensión de GeoAlgSpa a que CtrlMov necesite el error de tarea sobre SE(3) y la sensibilidad del logaritmo. Ese requisito está justificado para linealizar control geométrico de pose: 1.0.0 expone `se3_log` y `se3_jl/jr`, pero no compone el error relativo de dos poses ni entrega `J_l^{-1}`/`J_r^{-1}` como operadores de primera clase. La candidata agrega `vmar_geo_se3_pose_error` y `vmar_geo_se3_log_differential` y el transporte F; conserva A–E, los 107 símbolos previos, los 123 IDs previos, el ABI epoch 0 y el pin NumAlg 1.2.0. GEO-H03 sigue condicionado a un consumidor que exceda 16 factores.

El contrato define `e=log(T_ref^{-1} T_actual)` con marcos destino/origen coincidentes. El diferencial entrega `J_l(e)^{-1}` o `J_r(e)^{-1}` según la perturbación del error relativo. Su carta principal admite norma angular menor que π y rechaza el corte π para la derivada. Los gates comunicados en macOS pasaron: Release, ASan/UBSan, consumidor instalado, cotejo API/ABI, R CMD check y Python. Antes de publicar falta la auditoría SHA-256 del árbol exacto y revisar el diff. Véase [contrato GEO-H02](docs/GEO_H02_1.1.0.md), [resultados](docs/RESULTADOS_GEO_H02.md) y la [secuencia de aceptación macOS/CLion/RStudio](docs/SECUENCIA_ACEPTACION_1.1.0.md).

## Estado de publicación y validación

**Código fuente 1.0.0 publicado** en [GitHub](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa), rama `main`. Revisión de referencia del motor: [`1c6c574`](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa/commit/1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804). Linux: 11/11 CTest por perfil (Release y ASan/UBSan), 29/29 Python, 2/2 consumidores instalados, 2/2 consumidores E reutilizados sin recompilar, 24 132 registros acumulativos de oráculos, 336 comprobaciones F10. El investigador comunicó la aceptación macOS/R de 0.6.0 (4.231/4.231 contrastes y R CMD check OK). La evidencia publicada no acredita todavía una ejecución Final macOS/R de 1.0.0. SPEC-01 literal no recuperado. El [acta de cierre original](docs/ACTA_CIERRE_MP_F3.md) conserva el estado previo a la publicación. Publicar el código no equivale a certificar pruebas adicionales ni la ratificación literal de SPEC-01.


## Capacidades científicas

| Bloque | Responsabilidad | Operaciones FFI |
|---|---|---:|
| A | Fundamentos vectoriales, tensoriales y orientaciones | 37 |
| B | Grupos SO/SE, Lie, exponenciales, logaritmos y adjuntos | 40 |
| C | Movimiento, fuerza, inercia, energía y potencia espacial | 10 |
| D | Proyección, proximidad, intersecciones, interpolación y sensibilidad | 29 |
| E | Composición de transformaciones, Jacobianos y sensibilidad compuesta | 7 |
| F (candidata 1.1.0) | Error de pose SE(3) y diferencial del logaritmo | 2 |
| **Total 1.0.0 publicada** | | **123** |
| **Total candidata 1.1.0** | | **125** |

GeoAlgSpa especializa las operaciones algebraicas de NumAlg en geometría; la cinemática articulada corresponde a CinEstArt (MP-F4). Véase el [contrato de consumo MP-F4](docs/CONTRATO_CONSUMIDOR_MP_F4.md). Las transformaciones T_AB llevan coordenadas de B a A; se utilizan unidades SI, radianes, cuaterniones wxyz y twists en orden angular–lineal. Los dominios, tolerancias y límites se documentan en la especificación integral.

## Obtener las fuentes reproducibles

Desde un directorio de trabajo nuevo, en Terminal:

```sh
git clone https://github.com/RubenMoreValencia/vMAR.NumAlg.git
git -C vMAR.NumAlg checkout --detach 695af3e311f42e9b931d9541d01bc447bd61f5cf
git clone https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa.git
cd vMAR.GeoAlgSpa
shasum -a 256 -c SHA256SUMS
```

Estos comandos recuperan la base publicada 1.0.0; no contienen la candidata 1.1.0 de esta entrega. El paquete candidato adjunto incluye el manifiesto actualizado y las nuevas fuentes. En Linux se puede utilizar `sha256sum -c SHA256SUMS`. El manifiesto verifica los archivos con saltos de línea LF, salvo el propio manifiesto. Para reproducir el motor de referencia anterior a la revisión editorial, utilizar el commit indicado arriba; su manifiesto original corresponde al ZIP sellado, previo a la normalización de cinco CSV por Git. Para conservar las evidencias de una reproducción desde Terminal, establecer `VMAR_GEO_WORK` con la ruta de un directorio nuevo fuera del repositorio.

## Validación desde RStudio

Clonar o descomprimir con raíz `vMAR.GeoAlgSpa`, ajustar las rutas a la instalación local, reiniciar sesión (Session → Restart R), ejecutar en Console:

```r
setwd("~/Downloads/vMAR.GeoAlgSpa")
Sys.unsetenv(c("VMAR_GEO_WORK", "VMAR_GEOALGSPA_LIB", "VMAR_GEO_E_SOURCE"))
Sys.setenv(NUMALG_SOURCE=path.expand("~/Downloads/vMAR.NumAlg"),
           PYTHON=path.expand("~/.venvs/vmar-geo/bin/python"),
           MACOSX_DEPLOYMENT_TARGET="15.7")
source("reference/run_in_RStudio_MP_F3_Final.R")
```

Requiere CMake ≥3.21 y Clang/AppleClang con soporte C23, NumAlg 1.2.0, Python ≥3.10 con pip, setuptools≥77, wheel, NumPy y SciPy para oráculos; R con roxygen2 y testthat. Crea carpeta hermana `Validacion_GeoAlgSpa_Final_FECHA_HORA`, usa el lock de fuente, compila, valida y consume paquete R temporal sin instalación global ni enmascarar funciones. R CMD check estricto `--no-manual`; HF1 integrado. El runner exige directorio de trabajo nuevo y no reutiliza éxitos anteriores. Si se encuentra fuente E sellada (por defecto Downloads/vMAR.GeoAlgSpa_MP-F3-E_0.6.0), ejecuta el replay ABI, que también se puede configurar con VMAR_GEO_E_SOURCE. Si falta E, registra que el replay no se ejecutó.

## Terminal / CLion

```sh
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export PYTHON="$HOME/.venvs/vmar-geo/bin/python"
export MACOSX_DEPLOYMENT_TARGET=15.7
RUN_R=1 sh scripts/validar_mpf3final.sh
```

`RUN_R=0` (por defecto) valida el motor sin R. Ajuste las rutas al entorno; en Linux no se necesita `MACOSX_DEPLOYMENT_TARGET`. Si clonó ambas bibliotecas en el mismo directorio, desde la raíz de GeoAlgSpa puede usar `export NUMALG_SOURCE="$(cd ../vMAR.NumAlg && pwd)"`. El script imprime la ruta de la biblioteca instalada y de las evidencias. Abra CMakeLists.txt en CLion; si NumAlg está instalado, configure `CMAKE_PREFIX_PATH` a su prefijo. El lock fuente de NumAlg y símbolos AD se comprueban en la reproducción; no se requiere NumPy/SciPy en ejecución matemática del motor. El runner histórico `validar_mpf3final.sh` corresponde a la base 1.0.0; para el candidato 1.1.0 utilice su paquete CMake y el consumidor de `examples/installed_consumer`, que solicita la versión exacta 1.1.0. Mantenga NumAlg verificado.

## Consumo nativo C23

Con ambas bibliotecas instaladas y sus prefijos disponibles en `CMAKE_PREFIX_PATH`:

```cmake
find_package(vmar_geoalgspa 1.1.0 EXACT CONFIG REQUIRED)
# consumidor debe ser un target CMake ya definido.
target_link_libraries(consumidor PRIVATE vmar::vmar_geoalgspa)
```

Véase el [consumidor instalado](examples/installed_consumer/CMakeLists.txt) y el [preflight MP-F4](examples/installed_consumer/mpf4_preflight.c). NumAlg permanece como dependencia independiente.

## Ejemplo R

Después de ejecutar el runner:

```r
P <- unlist(lapply(1:3,function(i) vmar.geoalgspa::geo_lie("se3_exp",c(0,0,0,i*diag(3)[,i]),c(i,i+1))))
x <- c(1,2,3)
vmar.geoalgspa::geo_integracion("chain_apply",P,x) # 2,4,6
matrix(vmar.geoalgspa::geo_integracion("chain_jacobian",P,x),3,byrow=TRUE)
```

## Python

Instalar `bindings/python` (requiere setuptools≥77 y wheel). Establecer `VMAR_GEOALGSPA_LIB` con ruta absoluta del motor instalado (y NumAlg instalado en ubicación accesible al cargador). `from vmar_geoalgspa import GeoAlgSpa`; `GeoAlgSpa().integration(name,a,b=())`. Ejemplos y [cuaderno Jupyter](examples/GeoAlgSpa_1_0.ipynb). Oráculos independientes no sustituyen C23.

Desde la raíz, con el intérprete Python elegido y la biblioteca nativa ya instalada:

```sh
"$PYTHON" -m pip install ./bindings/python
# Asignar VMAR_GEOALGSPA_LIB a la ruta absoluta impresa por el script.
```

```python
from vmar_geoalgspa import GeoAlgSpa
geo = GeoAlgSpa()
print(geo.geometry("project_segment2", [2, 3], [0, 0, 4, 2]))
# (2.8, 1.4, 0.7, 1.788854...) — valores aproximados
```

## Especificación y evidencia

- [Especificación integral](docs/SPEC_GeoAlgSpa_1.0.0.md), [catálogo y contratos API/ABI](docs/API_ABI_1.0.0.md), [trazabilidad D04 reconstruida](docs/TRAZABILIDAD_MP_F3.csv), [trazabilidad Final](docs/TRAZABILIDAD_FINAL.csv).
- [Resultados](docs/RESULTADOS_MP_F3_FINAL.md), `evidence/` (registros Final Linux, R no ejecutado); `historical/` (no confundir ejecuciones históricas con Final).
- [Contrato consumidor MP-F4](docs/CONTRATO_CONSUMIDOR_MP_F4.md), [acta de cierre](docs/ACTA_CIERRE_MP_F3.md), [publicación GitHub Desktop](docs/GUIA_PUBLICACION_GITHUB_DESKTOP.md).

[Licencia MIT](LICENSE). Citar mediante [CITATION.cff](CITATION.cff) y registrar el commit exacto utilizado. Mantener diferenciadas las evidencias efectivamente ejecutadas y las verificaciones pendientes.

# vMAR.GeoAlgSpa — MP-F3-A · 0.2.0 candidato

**Filosofía DSNeuralRNAS · Fundamentos geométricos · C23 / R / Python**

Investigador: **Dr. Rubén Alexander More Valencia**, Universidad Nacional de Piura, Perú.

Biblioteca científica nativa independiente para geometría algebraica y espacial, construida sobre la API C23 real de **vMAR.NumAlg 1.2.0**. Este candidato amplía el prototipo 0.1.0; no es una publicación final de MP-F3. No requiere servidor, Colab, BLAS, LAPACK, NumPy ni SciPy para operar. NumPy/SciPy son exclusivamente oráculos de prueba.

## Alcance funcional

- Vectores 2D/3D: normalización escalada, ángulos, proyecciones, productos exterior y vectorial, skew/unskew.
- Tensores euclidianos de segundo orden: productos diádicos y transformación por bases ortonormales.
- SO(2): unidad compleja/polar, validación, composición mediante NumAlg NA-AD-01, inversa, acción y matrices.
- Cuaterniones: Hamilton crudo (sin normalización), conjugado, inversa algebraica, orientación normalizada, eje-ángulo, conversiones y acción.
- SO(3): composición, inversa, acción, diagnóstico de ortogonalidad y determinante. Se preservan exp/log SO3 y SE3 del candidato anterior como operaciones preliminares de B.
- 37 IDs matemáticos A, nueve operaciones históricas preliminares B y cinco símbolos de transporte: **51 símbolos públicos**. ABI experimental; no se congela aún la versión final.

API: [catálogo](docs/API.md) · [contrato](docs/CONTRATO_MATEMATICO.md) · [trazabilidad](docs/TRAZABILIDAD_MP_F3_A.csv) · [resultados](docs/RESULTADOS.md) · [revisión](docs/REVISION_MP_F3_A.md) · [fuentes](docs/FUENTES.md).

## 1. Compilar e instalar en macOS/CLion

Necesita CMake >= 3.21 con soporte C23 efectivo, Clang/AppleClang compatible, y **NumAlg 1.2.0 instalado**. El archivo ZIP de GeoAlgSpa contiene su propio código fuente completo, no una segunda copia del motor NumAlg. Ajuste `NUMALG_PREFIX` a su ruta real, donde se encuentran los archivos de instalación de NumAlg.

```sh
shasum -a 256 -c SHA256SUMS
export NUMALG_PREFIX="/ruta/real/al/prefijo/instalado/NumAlg"
cmake -S . -B build -DCMAKE_C_COMPILER=clang \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$NUMALG_PREFIX"
cmake --build build --parallel 4
ctest --test-dir build -V
cmake --install build --prefix "$HOME/opt/vmar-geoalgspa-0.2.0"
```

En CLion abra esta carpeta como proyecto CMake. Configure `-DCMAKE_PREFIX_PATH=/ruta/real/al/prefijo/instalado/NumAlg` en CMake options. Use el compilador AppleClang disponible y el perfil Release. Ejecute el target `geo_fundamentals` o CTest. El configure comprueba que existan `vmar_na_ad_layout` y `vmar_na_ad_run`; la identidad de fuente exacta se verifica por separado con el lock, no solo por existencia de símbolos. `CMAKE_C_STANDARD=23` es obligatorio; no degradar silenciosamente el estándar.

Para consumir la biblioteca desde otro proyecto CMake, use:

```cmake
find_package(vmar_geoalgspa 0.2.0 EXACT CONFIG REQUIRED)
target_link_libraries(mi_proyecto PRIVATE vmar::vmar_geoalgspa)
```

El consumidor independiente está en `examples/installed_consumer/`. Agregue ambos prefijos instalados a `CMAKE_PREFIX_PATH`. En macOS la biblioteca es `.dylib`, en Linux `.so`; no se entregan binarios Linux para usar en macOS.

## 2. Reproducción integral de las evidencias (recomendada)

Utilice el código fuente de NumAlg publicado (carpeta que contiene su `CMakeLists.txt`). El script crea prefijos independientes de prueba Release y ASan/UBSan; no modifica NumAlg ni reabre MP-F2. Requiere Python >= 3.10 con NumPy, SciPy, setuptools y wheel para validar e instalar el wrapper. Estos paquetes no son dependencias del motor.

```sh
export NUMALG_SOURCE="/ruta/real/vMAR.NumAlg"
sh scripts/validar_mpf3a.sh
```

Para incluir R (requiere R, roxygen2, testthat):

```sh
RUN_R=1 sh scripts/validar_mpf3a.sh
```

La salida indica el directorio de trabajo y evidencias. En macOS se desactiva únicamente LeakSanitizer si el perfil de AppleClang no lo soporta; ASan y UBSan permanecen activos. Puede fijar un directorio nuevo externo con `VMAR_GEO_WORK`, compilador con `CC`, intérprete con `PYTHON` y paralelismo con `JOBS`. Si un gate falla, no se declara PASS; revise el log correspondiente. El R gate exige ejecución real, regenera documentación en una copia temporal y verifica `Status: OK` de R CMD check (sin manual PDF).

## 3. Python, después de instalar el núcleo

```sh
python3 -m pip install ./bindings/python
export VMAR_GEOALGSPA_LIB="$HOME/opt/vmar-geoalgspa-0.2.0/lib/libvmar_geoalgspa.dylib"
python3 examples/fundamentos.py
python3 -m unittest discover -s bindings/python/tests -v
```

Use `.so` en Linux. El cargador necesita acceder a la biblioteca NumAlg instalada; compruebe `otool -L` en macOS o `ldd` en Linux si existen incidencias. El paquete Python es un consumidor de la biblioteca instalada, no contiene otro motor. Ejemplo:

```python
from vmar_geoalgspa import GeoAlgSpa
geo = GeoAlgSpa()
print(geo.cross3([1, 0, 0], [0, 1, 0]))  # (0, 0, 1)
print(geo.hamilton([1, 2, 3, 4], [5, 6, 7, 8]))  # (-60, 12, 30, 24)
r = geo.so2_from_angle(0.6)
print(geo.fundamental("so2_apply", r, [1, 0]))
```

## 4. R/RStudio, después de instalar el núcleo

```r
Sys.setenv(VMAR_GEOALGSPA_LIB = "~/opt/vmar-geoalgspa-0.2.0/lib/libvmar_geoalgspa.dylib")
# Usar una ruta absoluta real si file.exists() no reconoce la biblioteca.
Sys.setenv(VMAR_GEOALGSPA_LIB = path.expand(Sys.getenv("VMAR_GEOALGSPA_LIB")))
install.packages("./bindings/R", repos = NULL, type = "source")
library(vmar.geoalgspa)
geo_abrir()
geo_catalogo_fundamentos()
geo_fundamentos("cross3", c(1,0,0), c(0,1,0))
geo_fundamentos("hamilton", c(1,2,3,4), c(5,6,7,8))
```

`bindings/R` contiene roxygen2, NAMESPACE, Rd, ejemplos y pruebas testthat preparados; **no se han ejecutado R ni R CMD check en Linux**. Reproduzca con `RUN_R=1` o directamente con `Rscript scripts/validar_R.R /ruta/bindings/R /ruta/nueva/validacion_R`, con `VMAR_GEOALGSPA_LIB` apuntando al núcleo instalado. No confundir cotejo estático del catálogo con validación R.

## 5. Evidencia de esta candidatura

26/26 archivos de construcción NumAlg coinciden con el commit publicado; 44/44 del candidato anterior preservan su integridad. CTest Release **5/5**, ASan/UBSan en ambos motores **5/5**, 274 comprobaciones específicas por perfil, consumidor C23 independiente **1/1**, Python **14/14**, oráculo GEO-E01–03 **10.420 comparaciones** (9.260 numéricas, 993 exactas con 2.559 componentes bit a bit, 167 rechazos de rango esperados), regresión histórica **308/308** escenarios. Los resultados son del Linux ejecutado, no certificaciones de macOS ni cotas universales. Ver `evidence/execution_summary.json` y [resultados](docs/RESULTADOS.md).

## 6. Continuidad

MP-F3-A implementado funcionalmente en Linux, pendiente de reproducción macOS y aprobación. SPEC-01 literal completo no se localizó; CT05–CT06 se recuperaron de D06 y Plan Maestro. Las decisiones de API y tolerancias por operación son candidatas. MP-F3-B seguirá con SE(2), SO/SE, álgebras de Lie, exp/log, marcos, adjuntos y Jacobianos. C–E y la versión final 1.0.0 permanecen pendientes. No se ha publicado en GitHub. No se reabre NumAlg.

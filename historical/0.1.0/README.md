# vMAR.GeoAlgSpa — MP-F3 · versión funcional inicial 0.1.0

**Filosofía DSNeuralRNAS · geometría algebraica y espacial · C23 / R / Python**

Investigador: **Dr. Rubén Alexander More Valencia**, Universidad Nacional de Piura, Perú.

Esta carpeta es **una primera implementación funcional local, de ABI experimental**, dentro del Plan Maestro del ecosistema vMAR. No se ha publicado en GitHub; no debe confundirse con una nueva versión de `vMAR.NumAlg`. Su alcance se limita al subconjunto SO(3), cuaterniones y SE(3). Se ha conservado la separación de responsabilidades MP-RG-001/002/003.

## Responsabilidades y dependencia

- **vMAR.NumAlg 1.2.0** resuelve operaciones algebraicas generales: normas, GEMM, GEMV y transposición, usadas aquí mediante la API C23 real. Es una dependencia externa, no se incluye una copia de su código.
- **vMAR.GeoAlgSpa 0.1.0** implementa propiedades geométricas que NumAlg no representa: estructura SO(3), cuaterniones, SE(3), marcos, composiciones, exponenciales/logaritmos y operador adjunto.
- **R y Python** invocan la misma función de enlace `vmar_geo_bridge` compilada en C23, sin reimplementar los algoritmos geométricos en el lenguaje consumidor.

## Contrato geométrico candidato (sujeto a contraste final con Plan Maestro original)

1. Base numérica IEEE-754 binary64; no se promete exactitud bit a bit del cálculo de Lie ni de trigonometría.
2. Matrices C23 **row-major**, vectores columna; rotación activa y orientación dextrógira.
3. `T_AB` transforma coordenadas del marco `B` al marco `A`: `x_A=R_AB x_B+p_AB`. Ambos marcos tienen identificadores enteros positivos.
4. Cuaternión **[w,x,y,z]** con norma unitaria y elección de hemisferio canónico.
5. Twist/velocidad espacial **[ω_x,ω_y,ω_z,v_x,v_y,v_z]** (angular antes de lineal). Coordenadas de la traslación en SI, rotación en radianes.
6. `Ad_T` es, con el orden `[ω,v]`, la matriz por bloques `[[R,0],[[p]×R,R]]`.
7. Funciones atómicas: en un fallo el contenido previo de la salida permanece intacto. La composición rechaza marcos incompatibles.
8. Las fuentes disponibles del Plan Maestro especifican que las convenciones deben formalizarse, pero **no se ha recuperado una versión original que permita afirmar que estas elecciones concretas ya están ratificadas**. Se presentan como contrato interno del candidato 0.1.0, no como decisión histórica aprobada.

## Funciones disponibles

| Familia | Funciones públicas C23 |
|---|---|
| Validación | `vmar_geo_rotation_check` |
| Cuaternión | `vmar_geo_quat_normalize`, `vmar_geo_quat_multiply`, `vmar_geo_quat_to_so3`, `vmar_geo_so3_to_quat` |
| SO(3) | `vmar_geo_so3_exp`, `vmar_geo_so3_log` |
| SE(3) | `vmar_geo_se3_identity`, `vmar_geo_se3_compose`, `vmar_geo_se3_inverse`, `vmar_geo_se3_apply`, `vmar_geo_se3_exp`, `vmar_geo_se3_log`, `vmar_geo_se3_adjoint` |
| Interoperabilidad | `vmar_geo_bridge` para R `.C` y Python `ctypes` |

## Reproducción macOS/Linux

Necesita Clang/AppleClang con C23, CMake ≥ 3.21 y **NumAlg 1.2.0 ya instalado** con archivos `vmar_numalgConfig.cmake` accesibles por CMake. Ejemplo, desde la raíz de este paquete:

```sh
export NUMALG_PREFIX="$HOME/opt/vmar-numalg"  # ajustar a su instalación real
cmake -S . -B build -DCMAKE_C_COMPILER=clang \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$NUMALG_PREFIX"
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
cmake --install build --prefix "$HOME/opt/vmar-geoalgspa"
```

`CMakeLists.txt` verifica la disponibilidad del símbolo diferencial `vmar_na_ad_layout` incorporado por NumAlg 1.2.0, para impedir vincular silenciosamente un motor anterior. No reconstruye NumAlg ni modifica la instalación usada.

### Python

```sh
python3 -m pip install ./bindings/python
# macOS: libvmar_geoalgspa.dylib; Linux: libvmar_geoalgspa.so
export VMAR_GEOALGSPA_LIB="$HOME/opt/vmar-geoalgspa/lib/libvmar_geoalgspa.dylib"
python3 -m unittest discover -s bindings/python/tests -v
```

```python
from vmar_geoalgspa import GeoAlgSpa
geo = GeoAlgSpa()
xi = (0, 0, 0.2, 1, 0, 0)  # (omega, v)
pose = geo.exp_se3(xi, to_frame=10, from_frame=20)
print(geo.log_se3(pose, 10, 20))
print(geo.apply(pose, (1, 2, 3), 10, 20))
```

En Linux cambie `.dylib` por `.so`. Configure además el buscador de bibliotecas del sistema o RPATH para que el cargador encuentre NumAlg 1.2.0. No copie los binarios Linux de esta ejecución a macOS: recompílelos desde el código fuente.

### R / RStudio

```r
# Ejecutar tras instalar el núcleo C23 y NumAlg en macOS.
Sys.setenv(VMAR_GEOALGSPA_LIB="/ruta/a/libvmar_geoalgspa.dylib")
install.packages("./bindings/R", repos=NULL, type="source")
library(vmar.geoalgspa)
geo_abrir()
pose <- geo_se3_exp(c(0,0,0.2,1,0,0),10L,20L)
print(geo_se3_log(pose))
print(geo_se3_aplicar(pose,c(1,2,3)))
```

Código R con encabezados `roxygen2`, `NAMESPACE`, `man/*.Rd` y pruebas `testthat` incluidos. Es obligatorio **reproducir en RStudio macOS** `devtools::document()`, `devtools::test()` y `R CMD check` antes de una candidatura de publicación: estos controles **no se ejecutaron** en Linux, que no tiene R instalado.

## Validación reproducida en esta entrega

- Linux, Clang C23, con dependencia NumAlg 1.2.0 extraída del archivo proporcionado por el proyecto y compilada localmente.
- CTest Release: **3/3**; CTest GeoAlgSpa ASan/UBSan: **3/3** (dependencia NumAlg compilada en Release).
- Python `unittest`: **8/8**, usando realmente la biblioteca C23.
- Oráculo SciPy: **308 escenarios**, exp(log), SO3, SE3 y operador adjunto **PASS**. Consultar `evidence/scipy_oracle_linux.json`.
- Benchmarks comparativos de interfaz Python (no de núcleo puro) registrados en `evidence/benchmark_python_linux.json`.
- R, macOS, macOS/Apple Silicon y distribución de wheels binarios: **pendientes**; no se declara PASS.

## Alcance pendiente en MP-F3

SO(2), SE(2), Jacobianos de Lie izquierdo/derecho, sensibilidad direccional con tangentes múltiples de NumAlg, interpolación SLERP, diagnósticos avanzados, invariantes y dominio cerca de discontinuidades de log; después, composición con `vMAR.CinEstArt` (MP-F4). No corresponde iniciar de nuevo MP-F0, MP-F1 ni MP-F2.

## Estructura

`include/`, `src/`, `tests/`, `examples/`, `bindings/python/`, `bindings/R/`, `docs/`, `scripts/`, `evidence/`, `cmake/` y metadatos. Licencia MIT. Antes de publicar, revisar la exactitud del contrato, documentar los resultados locales y preservar el historial Git en repositorios existentes.

## Cuaderno reproducible

`examples/GeoAlgSpa_MP-F3_Colab.ipynb` contiene el montaje a partir de dos ZIP fuente, compilación C23 y visualización de marcos en Colab. Se entrega **sin ejecutar** en ese entorno; no atribuirle pruebas o métricas no reproducidas.

# vMAR.GeoAlgSpa — MP-F3-B · 0.3.0 candidato

**Filosofía DSNeuralRNAS · Grupos geométricos y álgebras de Lie · C23 / R / Python**

Investigador: **Dr. Rubén Alexander More Valencia**, Universidad Nacional de Piura, Perú.

Biblioteca científica nativa acumulativa A+B. Reutiliza vMAR.NumAlg 1.2.0, revisión 695af3e311f42e9b931d9541d01bc447bd61f5cf. No requiere Colab, servidor ni NumPy/SciPy para operar; éstos son oráculos independientes. Se preservan los 51 símbolos de 0.2.0, se añaden 13 funciones matemáticas y cuatro símbolos de transporte: 68 símbolos públicos. FFI A (37 IDs) y B (40 IDs) son protocolos experimentales distintos.

- A: vectores, tensores, SO2/SO3, cuaterniones y diagnósticos.
- B: SE2 completo, SO/SE exp/log, hat/vee, Ad/ad, Jacobianos izquierdo/derecho. Se mejoran las evaluaciones cerca de cero y el escalado del eje de SO3. Marcos explícitos en SE2/SE3. Jacobianos con dominio angular candidato <=2*pi, sin inversa prometida; exp admite ángulos no principales.
- C/D/E: aún pendientes según Plan Maestro; no se publica 1.0.0.

## Validación reproducible en macOS/Linux

Necesita CMake >=3.21 con soporte C23, Clang/AppleClang compatible y las fuentes de NumAlg 1.2.0 verificadas. En macOS utilice el entorno Python que ya contiene setuptools, wheel, NumPy y SciPy. En la carpeta extraída:

```sh
shasum -a 256 -c SHA256SUMS
export NUMALG_SOURCE="$HOME/Downloads/vMAR.NumAlg"
export PYTHON="$HOME/.venvs/vmar-geo/bin/python"
export MACOSX_DEPLOYMENT_TARGET=15.7  # macOS 15.7; ajustar si corresponde
RUN_R=1 sh scripts/validar_mpf3b.sh
```

El script comprueba las dependencias Python antes de compilar, contrasta el lock NumAlg, construye e instala NumAlg y GeoAlgSpa en un directorio temporal, ejecuta Release y ASan/UBSan, consumidor C23 instalado, Python instalado, oráculos A+B y benchmark A. En macOS transmite el mismo objetivo de despliegue a CMake y al compilador directo. Si RUN_R=1, requiere Rscript, roxygen2 y testthat, regenera documentación en una copia y ejecuta R CMD build/check. No modifica las fuentes selladas. Imprime el directorio de evidencias. Para Linux sin R utilice RUN_R=0 y el intérprete Python apropiado. Un aviso de enlace macOS no demuestra un error matemático; esta modificación debe validarse en macOS.

## CLion/CMake con una instalación previa de NumAlg

```sh
export NUMALG_PREFIX="/ruta/al/prefijo/instalado/NumAlg"
cmake -S . -B build -DCMAKE_C_COMPILER=clang \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$NUMALG_PREFIX"
cmake --build build --parallel 4
ctest --test-dir build -V
cmake --install build --prefix "$HOME/.local/vmar-geoalgspa"
```

En CLion abra la carpeta raíz; configure CMAKE_PREFIX_PATH y, para macOS, CMAKE_OSX_DEPLOYMENT_TARGET=15.7 según su sistema. La biblioteca es nativa; las interfaces R/Python llaman al mismo motor. `VMAR_GEOALGSPA_LIB` debe señalar el archivo instalado .dylib o .so (el script lo configura para sus pruebas). Use el directorio de NumAlg instalado y su configuración de enlace accesible al consumidor.

## API y ejemplos

C23: `include/vmar_geoalgspa/geoalgspa.h`. Ejemplos nativos: `examples/consumer.c`, `examples/installed_consumer/`. Python: `examples/lie.py`. R: `examples/lie.R`. Se conserva la API histórica A.

```python
from vmar_geoalgspa import GeoAlgSpa
geo = GeoAlgSpa()
x = (0.3, 1., 2.)
pose = geo.lie('se2_exp', x, (1, 2))
print(geo.lie('se2_log', pose))
print(geo.lie('se2_jl', x))
```

Instalar la interfaz Python desde `bindings/python` con el mismo intérprete. En R, instalar el paquete desde `bindings/R`; consulte `scripts/validar_R.R` para la validación formal. No se ha ejecutado R en Linux. La API B devuelve arreglos planos por filas; poses SE2 `[c,s,px,py,to,from]`, SE3 `[R(9),p(3),to,from]`.

## Documentación y evidencia

- [API B](docs/API_MP_F3_B.md) · [Contrato B](docs/CONTRATO_MP_F3_B.md) · [Protocolo B](docs/PROTOCOLO_VALIDACION_B.md) · [Trazabilidad B](docs/TRAZABILIDAD_MP_F3_B.csv) · [Resultados B](docs/RESULTADOS_MP_F3_B.md).
- [API A](docs/API.md) · [Contrato A](docs/CONTRATO_MATEMATICO.md) · [Fuentes](docs/FUENTES.md) · [Continuidad](docs/CONTINUIDAD_MP_F3.md).
- `evidence/`: ejecución real Linux A+B: 6/6 Release, 6/6 ASan/UBSan, 20/20 Python, GEO-E04–08 4752/4752, GEO-E01–03 10420/10420 y 308/308 regresión histórica. `historical/0.2.0/` preserva el candidato anterior y sus evidencias documentales.

Pendientes: reproducción macOS B, R CMD check y recuperación literal SPEC-01, aceptación del contrato (incluido dominio de Jacobianos), rendimiento específico B y validación de magnitudes extremas. Sin publicación remota. MIT.

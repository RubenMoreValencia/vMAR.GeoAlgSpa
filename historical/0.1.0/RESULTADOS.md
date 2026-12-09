# Resultados observados · MP-F3 vMAR.GeoAlgSpa 0.1.0

Fecha de esta ejecución: 2026-12-08. Plataformas evaluadas: **Linux x86_64, Clang, C23**. Dependencia NumAlg 1.2.0 extraída de la carpeta proporcionada en este proyecto, compilada e instalada localmente. Los resultados de NumAlg publicados no fueron repetidos ni contabilizados como nuevos.

| Control | Evidencia | Estado |
|---|---|---|
| Configuración/build NumAlg como dependencia | CMake y compilación local con código base intacto | OK |
| Build GeoAlgSpa Release | Clang, C23, flags estrictos | OK |
| CTest Release | 3 pruebas | 3/3 PASS |
| CTest GeoAlgSpa ASan+UBSan | 3 pruebas | 3/3 PASS |
| Python ctypes a C23 | 8 pruebas, biblioteca cargada directamente | 8/8 PASS |
| Contraste NumPy/SciPy | 308 escenarios independientes, operaciones SO3 y SE3 | 308/308 PASS |
| R CMD check/testthat | R no instalado en este entorno | NO EJECUTADO |
| macOS / AppleClang | Ambiente remoto del investigador | NO EJECUTADO |
| Publicación GitHub | No se autorizó publicación | NO REALIZADA |

## Contrastes cuantitativos máximos observados

`SO3`: **7.771561172376096e-16**; `SE3`: **3.425038030968608e-14**; `SE3 exp(log)`: **3.4361402612148595e-14**; operador adjunto: **4.440892098500626e-16**. Las diferencias se midieron en valores absolutos de matrices dentro del conjunto ejecutado, no como cotas globales.

El ensayo incluye 8 ángulos especiales (incluidos 0, 1e-12 y π−1e-9) y 300 casos reproducibles con semilla fija. Los tests de propiedad internos incluyen atomicidad al error y rechazo de incompatibilidad de marcos. El conjunto no cubre todo el espectro de singularidades, valores extremos o composición de cadenas largas.

## Benchmark de interfaz Python

En Linux, 5 calentamientos, 20 repeticiones de 1000 llamadas al mismo ángulo: nativo `ctypes→C23/NumAlg` mediana **8.18 μs/llamada**; SciPy Python API mediana **9.00 μs/llamada**. Se presentan exclusivamente como medidas **exploratorias de interfaz de este equipo**, no como superioridad computacional general, ni como tiempos C23 puro. Incluyen diferencias de empaquetado, caché, wrapper y trabajo por llamada. Consultar `evidence/benchmark_python_linux.json` para p95 y mínimo.

## Limitaciones reales

- No se ejecutaron oráculos de exactitud para todos los ángulos θ fuera del rango principal ni análisis de condicionamiento de log en su corte.
- No se midió RSS ni workspace de la biblioteca geométrica; solo se usan buffers locales pequeños de tamaño fijo.
- La biblioteca NumAlg enlazada con ASan/UBSan de GeoAlgSpa estaba compilada en Release, por lo que no se atribuye cobertura de sanitizadores a la implementación NumAlg.
- La distribución no incluye binarios ni wheels para macOS; R no se ha validado.
- No se dispone de declaración final sobre las convenciones originales específicas, que deben revisarse antes de congelar la API.

# 1.1.0 — GEO-H02 · MP-F5 preparación

- Agrega error corporal de tarea SE(3), `log(T_ref^{-1} T_actual)`, y diferencial izquierda/derecha del logaritmo con cortes explícitos en la carta principal.
- Añade el protocolo F con dos operaciones, wrappers C23/R/Python y pruebas de fronteras, derivación numérica local y errores de marco.
- Preserva los protocolos A–E, las 107 firmas/símbolos anteriores, los 123 IDs previos, ABI epoch 0 y el lock NumAlg 1.2.0. GEO-H03 continúa condicionado a evidencia de un consumidor que exceda 16 factores.
- Aceptación macOS comunicada: CTest Release 12/12, ASan/UBSan 12/12, consumidor instalado 2/2, API/ABI 113/113 símbolos y formas A–E/F 123/123 + 2/2, R CMD check `Status: OK` y Python 33/33. La preparación directiva y la trazabilidad de publicación se documentan en `docs/ACTA_PUBLICACION_1.1.0.md`.

---

# 1.0.0 — MP-F3-Final (published source)

- Documentation review, 2026-12-09: clarify publication status, extend bilingual quickstart, update citation metadata and integrity manifest for the published LF-normalized tree. No changes to the mathematical engine, API/ABI or historical evidence. Original engine commit: `1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`. Historical entries retain their original validation status.

- Preserve all 14 E mathematical source files, 107 public symbols, 123 FFI protocol contracts and native loader ABI epoch 0; NumAlg 1.2.0 unchanged.
- Add F01–F06 boundary oracle (265 comparisons, four expected rejections), F10 installed consumer (336 checks on 1..16 chain factors), ABI replay E→Final, full A–E regression, isolated B/C benchmark with three trials and reproducible Final RStudio entry point.
- Consolidate scientific, computational and API/ABI specifications; retain previous contracts and historic evidence. HF1 retained. Source folder named vMAR.GeoAlgSpa for GitHub Desktop; original delivery preceded remote publication.
- Linux Release and ASan/UBSan 11/11 each, installed consumers 2/2, E-linked replay 2/2, Python 29/29. Final macOS/R and SPEC-01 source ratification pending; E macOS/R acceptance reported by researcher. See docs/ACTA_CIERRE_MP_F3.md.

---

# 0.6.0 — MP-F3-E candidato

- Cinco operaciones tipadas de integración SE(3), siete FFI, 107 símbolos; 98 preservados, 116 contratos ABI/tamaño anteriores verificados.
- Composición, Jacobianos, múltiples tangentes, álgebra espacial compuesta, proximidad y sensibilidad; E19 fixture compartido, E15–E20.
- Linux: 10/10 por perfil, Python 29/29, 2306 comparaciones y 4 rechazos; consumidor D ejecutado contra E sin recompilación. HF1 integrado, R/macOS E pendientes.
- Contrato consumidor MP-F4, especificación acumulativa, no publicación remota.

# 0.5.0 — MP-F3-D candidato

- 29 operaciones FFI D; 12 funciones matemáticas y cuatro de transporte; 98 símbolos C23, 82 preservados. Geometría 2D/3D, clasificación y proximidad, interpolación SO/SE/cuaterniones, Jacobianos y sensibilidad múltiple con NA-AD-01.
- Contrato D ampliado, oráculos E11–E14, benchmark D, adaptadores Python y R registrados. HF1 se incorpora permanentemente, con arranque NAMESPACE y `Status: OK` obligatorio.
- Linux: 8/8 Release y ASan/UBSan, consumidor instalado 1/1, Python 25/25, 4528 comparaciones D y 5 rechazos. Regresiones A+B+C ejecutadas; R/macOS D pendientes. No publicación remota.

# 0.4.0 — MP-F3-C (candidate)
- Spatial algebra: motion/force actions, cross operators, inertia construction/check/reframe, momentum, energy, power.
- Native C protocol with ten operations; 82 public symbols including all 68 previous symbols.
- R01: Unicode escapes in executable R code; UTF-8 documentation preserved.
- R02: registered native R adapter, with dynamic binding and independent ABI checks for A/B/C. No duplicate engine; R runtime verification pending.
- Python license SPDX expression; setuptools>=77 preflight.
- RStudio direct runner with independent R oracle, no new project or global package install.
- Linux actual native/installed-consumer/Python/oracle gates completed; macOS and R remain pending.

# 0.3.0 — MP-F3-B, candidato funcional (2026-12-08)

- SE2 con siete operaciones tipadas, dos adjuntos SO, cuatro operadores genéricos Lie y cuatro símbolos FFI B. 68 símbolos públicos: 51 preservados, 17 añadidos. Protocolo B de 40 IDs, separado de A.
- Estabilización SO3 exp y SE3 exp/log; Jacobianos izquierdo/derecho por serie escalada y duplicación usando GEMM NumAlg; dominio angular candidato hasta 2*pi. Sin inversa prometida.
- Validación Linux real: 6/6 Release y sanitizers, 346 comprobaciones B y 274 A por perfil, 20/20 Python instalado, 4752/4752 GEO-E04–08, 10420/10420 A, 308/308 históricos, consumidor instalado 1/1. NumAlg lock 26/26. R catálogo cotejado estáticamente 40/40; R y macOS B pendientes.
- Preflight Python y objetivo macOS uniforme. Candidato no publicado, SPEC-01 literal y ratificación de contratos pendientes.

# 0.2.0 — MP-F3-A, candidato funcional (2026-12-08)

- 32 nuevos símbolos matemáticos, 37 operaciones del bloque A junto con cinco capacidades conservadas. Nueve operaciones preliminares B conservadas; 51 símbolos exportados incluidos cinco de transporte.
- Normalización escalada de vectores y cuaterniones, producto vectorial/exterior con reducciones exactas, tensor diádico y cambios de base 2D/3D; SO2 nativo sobre producto complejo NumAlg NA-AD-01.
- Hamilton crudo, conjugación e inversa algebraica diferenciados de composición unitaria, conversiones eje-ángulo, SO3, diagnósticos y acción. Se conserva la interfaz histórica y se añade una FFI A experimental con capacidades explícitas.
- Contraste de 26/26 archivos de construcción NumAlg con commit publicado 695af3e311f42e9b931d9541d01bc447bd61f5cf; fuente sin modificación. Base 0.1.0 44/44. Linux: CTest 5/5 por perfil Release y ASan/UBSan (ambas bibliotecas), 274 comprobaciones específicas por perfil, consumidor C23 instalado 1/1, Python 14/14; GEO-E01–03 10.420 comparaciones (167 rechazos RANGE esperados), 308/308 escenarios de regresión histórica. R catálogo cotejado estáticamente 37/37; R runtime/macOS/R CMD check pendientes.
- Se retira Colab del producto operacional; ejemplos C23/R/Python. Candidato sin publicación, SPEC-01 literal pendiente, contratos A y ABI no ratificados como finales.

# 0.1.0 — MP-F3, candidato funcional local (2026-12-08)

- SO3, cuaterniones, SE3, exponenciales/logaritmos, adjunto, marcos y API experimental. NumAlg 1.2.0 como dependencia.
- Linux: 3/3 Release y sanitizers, Python 8/8 y 308/308 escenarios SciPy. R/macOS no ejecutados. Evidencia histórica preservada en `historical/0.1.0/`.
# 1.2.0 candidate — NumAlg 1.3.0 integration

- Added native `geo_lie_jacobian_h` operation through NumAlg NA-H matrix exponential, with explicit caller-owned work buffers.
- Added independent G FFI bridge (ABI 10000); existing B interface is preserved and SOVERSION remains 0.
- Pinned consumed NumAlg source blobs to commit `3f358526315363b17569ae3a00ba37a810f92695`; CMake checks NA-AD-01 and NA-H symbols.
- Exposed the operation in R and Python. No build, numerical acceptance, package check or publication has been performed for this candidate.

# 1.1.0 candidata — GEO-H02 · MP-F5 preparación

- Agrega error corporal de tarea SE(3), `log(T_ref^{-1} T_actual)`, y diferencial izquierda/derecha del logaritmo con cortes explícitos en la carta principal.
- Añade el protocolo F con dos operaciones, wrappers C23/R/Python y pruebas de fronteras, derivación numérica local y errores de marco.
- Preserva los protocolos A–E, las 107 firmas/símbolos anteriores, los 123 IDs previos, ABI epoch 0 y el lock NumAlg 1.2.0. GEO-H03 continúa condicionado a evidencia de un consumidor que exceda 16 factores.
- Aceptación macOS comunicada: CTest Release 12/12, ASan/UBSan 12/12, consumidor instalado 2/2, API/ABI 113/113 símbolos y formas A–E/F 123/123 + 2/2, R CMD check `Status: OK` y Python 33/33. Auditoría SHA-256 y revisión del diff pendientes antes de preparar la publicación. Véanse `docs/GEO_H02_1.1.0.md` y `docs/RESULTADOS_GEO_H02.md`.

---

# 1.0.0 — MP-F3-Final (published source)

- Documentation review, 2026-12-09: clarify publication status, extend bilingual quickstart, update citation metadata and integrity manifest for the published LF-normalized tree. No changes to the mathematical engine, API/ABI or historical evidence. Original engine commit: `1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`. Historical entries retain their original validation status.

- Preserve all 14 E mathematical source files, 107 public symbols, 123 FFI protocol contracts and native loader ABI epoch 0; NumAlg 1.2.0 unchanged.
- Add F01–F06 boundary oracle (265 comparisons, four expected rejections), F10 installed consumer (336 checks on 1..16 chain factors), ABI replay E→Final, full A–E regression, isolated B/C benchmark with three trials and reproducible Final RStudio entry point.
- Consolidate scientific, computational and API/ABI specifications; retain previous contracts and historic evidence. HF1 retained. Source folder named vMAR.GeoAlgSpa for GitHub Desktop; original delivery preceded remote publication.
- Linux Release and ASan/UBSan 11/11 each, installed consumers 2/2, E-linked replay 2/2, Python 29/29. Final macOS/R and SPEC-01 source ratification pending; E macOS/R acceptance reported by researcher. See docs/ACTA_CIERRE_MP_F3.md.

---

# 0.6.0 — MP-F3-E candidato

- Cinco operaciones tipadas de integración SE(3), siete FFI, 107 símbolos; 98 preservados, 116 contratos ABI/tamaño anteriores verificados.
- Composición, Jacobianos, múltiples tangentes, álgebra espacial compuesta, proximidad y sensibilidad; E19 fixture compartido, E15–E20.
- Linux: 10/10 por perfil, Python 29/29, 2306 comparaciones y 4 rechazos; consumidor D ejecutado contra E sin recompilación. HF1 integrado, R/macOS E pendientes.
- Contrato consumidor MP-F4, especificación acumulativa, no publicación remota.

# 0.5.0 — MP-F3-D candidato

- 29 operaciones FFI D; 12 funciones matemáticas y cuatro de transporte; 98 símbolos C23, 82 preservados. Geometría 2D/3D, clasificación y proximidad, interpolación SO/SE/cuaterniones, Jacobianos y sensibilidad múltiple con NA-AD-01.
- Contrato D ampliado, oráculos E11–E14, benchmark D, adaptadores Python y R registrados. HF1 se incorpora permanentemente, con arranque NAMESPACE y `Status: OK` obligatorio.
- Linux: 8/8 Release y ASan/UBSan, consumidor instalado 1/1, Python 25/25, 4528 comparaciones D y 5 rechazos. Regresiones A+B+C ejecutadas; R/macOS D pendientes. No publicación remota.

# 0.4.0 — MP-F3-C (candidate)
- Spatial algebra: motion/force actions, cross operators, inertia construction/check/reframe, momentum, energy, power.
- Native C protocol with ten operations; 82 public symbols including all 68 previous symbols.
- R01: Unicode escapes in executable R code; UTF-8 documentation preserved.
- R02: registered native R adapter, with dynamic binding and independent ABI checks for A/B/C. No duplicate engine; R runtime verification pending.
- Python license SPDX expression; setuptools>=77 preflight.
- RStudio direct runner with independent R oracle, no new project or global package install.
- Linux actual native/installed-consumer/Python/oracle gates completed; macOS and R remain pending.

# 0.3.0 — MP-F3-B, candidato funcional (2026-12-08)

- SE2 con siete operaciones tipadas, dos adjuntos SO, cuatro operadores genéricos Lie y cuatro símbolos FFI B. 68 símbolos públicos: 51 preservados, 17 añadidos. Protocolo B de 40 IDs, separado de A.
- Estabilización SO3 exp y SE3 exp/log; Jacobianos izquierdo/derecho por serie escalada y duplicación usando GEMM NumAlg; dominio angular candidato hasta 2*pi. Sin inversa prometida.
- Validación Linux real: 6/6 Release y sanitizers, 346 comprobaciones B y 274 A por perfil, 20/20 Python instalado, 4752/4752 GEO-E04–08, 10420/10420 A, 308/308 históricos, consumidor instalado 1/1. NumAlg lock 26/26. R catálogo cotejado estáticamente 40/40; R y macOS B pendientes.
- Preflight Python y objetivo macOS uniforme. Candidato no publicado, SPEC-01 literal y ratificación de contratos pendientes.

# 0.2.0 — MP-F3-A, candidato funcional (2026-12-08)

- 32 nuevos símbolos matemáticos, 37 operaciones del bloque A junto con cinco capacidades conservadas. Nueve operaciones preliminares B conservadas; 51 símbolos exportados incluidos cinco de transporte.
- Normalización escalada de vectores y cuaterniones, producto vectorial/exterior con reducciones exactas, tensor diádico y cambios de base 2D/3D; SO2 nativo sobre producto complejo NumAlg NA-AD-01.
- Hamilton crudo, conjugación e inversa algebraica diferenciados de composición unitaria, conversiones eje-ángulo, SO3, diagnósticos y acción. Se conserva la interfaz histórica y se añade una FFI A experimental con capacidades explícitas.
- Contraste de 26/26 archivos de construcción NumAlg con commit publicado 695af3e311f42e9b931d9541d01bc447bd61f5cf; fuente sin modificación. Base 0.1.0 44/44. Linux: CTest 5/5 por perfil Release y ASan/UBSan (ambas bibliotecas), 274 comprobaciones específicas por perfil, consumidor C23 instalado 1/1, Python 14/14; GEO-E01–03 10.420 comparaciones (167 rechazos RANGE esperados), 308/308 escenarios de regresión histórica. R catálogo cotejado estáticamente 37/37; R runtime/macOS/R CMD check pendientes.
- Se retira Colab del producto operacional; ejemplos C23/R/Python. Candidato sin publicación, SPEC-01 literal pendiente, contratos A y ABI no ratificados como finales.

# 0.1.0 — MP-F3, candidato funcional local (2026-12-08)

- SO3, cuaterniones, SE3, exponenciales/logaritmos, adjunto, marcos y API experimental. NumAlg 1.2.0 como dependencia.
- Linux: 3/3 Release y sanitizers, Python 8/8 y 308/308 escenarios SciPy. R/macOS no ejecutados. Evidencia histórica preservada en `historical/0.1.0/`.

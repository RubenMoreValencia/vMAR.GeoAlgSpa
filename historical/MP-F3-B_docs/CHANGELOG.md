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

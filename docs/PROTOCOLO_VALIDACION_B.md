# Protocolo ejecutado MP-F3-B

El código `tests/geo_lie.c` verifica contratos y casos analíticos; `tests/oracle_lie.py` contrasta los 40 IDs B desde la instalación Python con oráculos independientes, sin reutilizar fórmulas internas de Jacobianos. Semilla 7312026, 64 escenarios por grupo (16 fronteras angulares y 48 pseudoaleatorios), más 3 rotaciones no principales por grupo (12). Incluye 0, 1e-15, 1e-10, 1e-6, 1e-4, entorno de 1e-3, entorno de pi y 2*pi exacto sobre un eje. J fuera de carta se rechaza explícitamente. Los ángulos no principales de exp se prueban en 3*pi, 20 y 100 rad. Magnitudes traslacionales nominales; no es un banco universal de condicionamiento.

| Experimento | Oráculo |
|---|---|
| GEO-E04 | Ortogonalidad y determinante |
| GEO-E05 | Hat/vee, expm de matriz homogénea, reconstrucción exp(log(T)), coordenadas log en rama principal |
| GEO-E06 | Composición/inversa/identidad SE2/SE3 mediante matrices homogéneas |
| GEO-E07 | IDs de marco exactos, acción sobre puntos y rechazo de marcos incompatibles |
| GEO-E08 | ad por conmutador de matrices, Ad por conjugación, Jacobianos por expm de matriz aumentada y expm_frechet, J_l=Ad J_r, J_r(x)=J_l(-x), rechazo fuera del dominio |

Se compara max_i |a_i-b_i|/(1+|b_i|) <= 2e-10 salvo comparaciones exactas especificadas en el código. Se registra también el máximo error absoluto. Una comprobación compara un arreglo completo; no equivale a una observación estadísticamente independiente ni a un único escalar. El oráculo expm_frechet calcula la derivada de la exponencial por un algoritmo independiente. GEO-E01–E03 se repiten sin cambiar semillas ni tolerancias; se repiten también los 308 casos SciPy históricos de SO3/SE3. El protocolo completo es reproducible con `scripts/validar_mpf3b.sh` y dependencias de oráculo disponibles. R y macOS deben ser verificados por ejecución real, no por inferencia desde Linux.

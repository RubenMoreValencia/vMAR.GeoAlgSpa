# Catálogo operativo C23 y FFI — vMAR.GeoAlgSpa 0.1.0

Consultar las declaraciones exactas en `include/vmar_geoalgspa/geoalgspa.h`.

## Mapa de operaciones nativas

- `rotation_check(R,eps)`: valida entrada SO3, sin corrección automática.
- `quat_normalize(q)`: norma vía NumAlg, signo canónico; `q=0` es error.
- `quat_multiply(a,b)`: Hamilton, devuelve cuaternión unitario.
- `quat_to_so3(q)` / `so3_to_quat(R)`: conversiones geometría-Lie; no hay duplicación en R/Python.
- `so3_exp(ω)` / `so3_log(R)`: mapa de Rodrigues y log principal (corte en π).
- `se3_identity(frame)`: identidad del mismo marco.
- `se3_compose(T_AB,T_BC)` / `se3_inverse(T_AB)`: composición con marcos, NumAlg GEMM/transpose/GEMV.
- `se3_apply(T_AB,p_B)`: punto en marco B a marco A.
- `se3_exp([ω,v],to,from)` / `se3_log(T)`: mapas de Lie.
- `se3_adjoint(T)`: adjunto angular-lineal `[R,0;skew(p)R,R]`.

## FFI para R/Python

`void vmar_geo_bridge(int *op, double a[12], double b[12], double out[36], int frames[4], int *status)`.

| op | Acción | Entrada A | Entrada B | Primeros valores de salida |
|---|---|---|---|---|
| 1 | quat_normalize | q4 | — | q4 |
| 2 | quat_multiply | q4 | q4 | q4 |
| 3 | so3_exp | ω3 | — | R9 |
| 4 | so3_log | R9 | — | ω3 |
| 5 | se3_compose | R9+p3 | R9+p3 | R9+p3 |
| 6 | se3_inverse | R9+p3 | — | R9+p3 |
| 7 | se3_apply | R9+p3 | punto3 | punto3 |
| 8 | se3_exp | ξ6=[ω,v] | — | R9+p3 |
| 9 | se3_log | R9+p3 | — | ξ6=[ω,v] |
| 10 | se3_adjoint | R9+p3 | — | Ad36 |
| 11 | quat_to_so3 | q4 | — | R9 |
| 12 | so3_to_quat | R9 | — | q4 |

`frames[4] = {a_to,a_from,b_to,b_from}`. En composición los dos primeros valores se actualizan para reflejar `T_AC`; en inversión se intercambian. Operaciones sin marco no usan las etiquetas pero los consumidores validan IDs positivos. `status` retorna 0 OK, 1 ARGUMENT, 2 NONFINITE, 3 FRAME, 4 GEOMETRY, 5 NUMALG.

La ABI está en etapa **experimental**; vMAR.NumAlg conserva intacta su ABI. Esta FFI es de tipo `.C` y se documenta para evitar ABI con estructuras por valor en consumidores extranjeros.

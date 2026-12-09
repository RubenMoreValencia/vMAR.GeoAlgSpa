# API MP-F3-B 0.3.0 (candidata)

La API C23 se declara en `include/vmar_geoalgspa/geoalgspa.h`. Se preservan los símbolos de A. B tiene un protocolo separado `vmar_geo_b_abi()` = 10000; `vmar_geo_b_sizes`, `vmar_geo_b_eval` y `vmar_geo_b_bridge`. Capacidades en doubles. Las entradas requieren longitud exacta; la salida admite capacidad superior sin escribir padding. Poses SE2 `[c,s,px,py,to,from]`, SE3 `[R(9),p(3),to,from]`; IDs de marco enteros positivos representables exactamente en uint32. Matrices row-major. `GeoAlgSpa.lie` y `geo_lie` llaman al mismo núcleo.

| ID | Operación | a | b | salida |
|---:|---|---:|---:|---:|
| 1 | `so2_hat` | 1 | 0 | 4 |
| 2 | `so2_vee` | 4 | 0 | 1 |
| 3 | `so3_hat` | 3 | 0 | 9 |
| 4 | `so3_vee` | 9 | 0 | 3 |
| 5 | `se2_hat` | 3 | 0 | 9 |
| 6 | `se2_vee` | 9 | 0 | 3 |
| 7 | `se3_hat` | 6 | 0 | 16 |
| 8 | `se3_vee` | 16 | 0 | 6 |
| 9 | `so2_exp` | 1 | 0 | 2 |
| 10 | `so2_log` | 2 | 0 | 1 |
| 11 | `so3_exp` | 3 | 0 | 9 |
| 12 | `so3_log` | 9 | 0 | 3 |
| 13 | `se2_exp` | 3 | 2 | 6 |
| 14 | `se2_log` | 6 | 0 | 3 |
| 15 | `se2_identity` | 1 | 0 | 6 |
| 16 | `se2_compose` | 6 | 6 | 6 |
| 17 | `se2_inverse` | 6 | 0 | 6 |
| 18 | `se2_apply` | 6 | 2 | 2 |
| 19 | `se2_adjoint` | 6 | 0 | 9 |
| 20 | `se3_exp` | 6 | 2 | 14 |
| 21 | `se3_log` | 14 | 0 | 6 |
| 22 | `se3_identity` | 1 | 0 | 14 |
| 23 | `se3_compose` | 14 | 14 | 14 |
| 24 | `se3_inverse` | 14 | 0 | 14 |
| 25 | `se3_apply` | 14 | 3 | 3 |
| 26 | `se3_adjoint` | 14 | 0 | 36 |
| 27 | `so2_adjoint` | 2 | 0 | 1 |
| 28 | `so3_adjoint` | 9 | 0 | 9 |
| 29 | `so2_ad` | 1 | 0 | 1 |
| 30 | `so3_ad` | 3 | 0 | 9 |
| 31 | `se2_ad` | 3 | 0 | 9 |
| 32 | `se3_ad` | 6 | 0 | 36 |
| 33 | `so2_jl` | 1 | 0 | 1 |
| 34 | `so2_jr` | 1 | 0 | 1 |
| 35 | `so3_jl` | 3 | 0 | 9 |
| 36 | `so3_jr` | 3 | 0 | 9 |
| 37 | `se2_jl` | 3 | 0 | 9 |
| 38 | `se2_jr` | 3 | 0 | 9 |
| 39 | `se3_jl` | 6 | 0 | 36 |
| 40 | `se3_jr` | 6 | 0 | 36 |

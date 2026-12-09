# API y ABI — vMAR.GeoAlgSpa 1.0.0

Estado: candidato Final, 107 símbolos C23 preservados de 0.6.0; cinco protocolos FFI con 123 operaciones, todos ABI 10000. El ABI nativo mantiene época `SOVERSION=0`; versión de distribución 1.0.0. No cambia layout ni firma ni identificadores de E; 14 archivos src idénticos. El lock de símbolos y dimensiones se verifica en ejecución. Linux: dos consumidores E ejecutados con Final sin recompilar; macOS por reproducir. Este documento no certifica compatibilidad de cualquier compilador, arquitectura o consumidor.

## Contratos de uso

- Encabezado general `vmar_geoalgspa/geoalgspa.h`; complementos `spatial.h`, `geometry.h`, `integration.h`. Las firmas tipadas y capacidades son normativas. CMake target `vmar::vmar_geoalgspa`. Los 107 nombres exactos están en `../evidence/public_symbols.txt`; los protocolos están fijados en `FFI_1_0_LOCK.csv`.
- `vmar_geo_X_abi()` devuelve 10000 para X=a,b,c,d,e. `vmar_geo_X_sizes(op, counts)` devuelve (ac,bc,oc lógica). `vmar_geo_X_eval(op,a,ac,b,bc,out,oc)` requiere entradas de longitud exacta y capacidad de salida mínima; b puede ser NULL sólo cuando bc=0. `_bridge` usa tamaños `int` para R `.C` y retorna estado por puntero. El legado `vmar_geo_bridge` se conserva con buffers 12/12/36 y cuatro enteros de marco, sin formar parte de los 123 IDs. Véase encabezado para su contrato particular.
- SO2 = c,s; SO3 = 9 por filas; quaternion w,x,y,z; SE2 = c,s,px,py,to,from; SE3 = R9,p3,to,from. ID uint32 positivo en slots double de protocolos nuevos; R legado usa entero firmado. E concatena 3 SE3 de 14; C tipado admite 1..16. Twist angular primero. Las matrices se reconstruyen por filas.
- 0 OK, 1 argumento, 2 no finito, 3 marco, 4 geometría o kink, 5 NumAlg, 6 rango, 7 entorno, 8 capacidad. No confundir clases de intersección 1..7 con estados. No se debe usar la salida después de error. Buffers propiedad del consumidor; respetar tamaño/alineación y alias exacto documentado. Los encabezados no permiten verificar un puntero inválido. No se garantiza solapamiento parcial. No hay handles de los operadores matemáticos.
- El paquete R `vmar.geoalgspa` registra rutinas `geo_legacy`, `geo_a`, `geo_b`, `geo_c`, `geo_d`, `geo_e`, y las rutinas de binding; `geo_abrir` enlaza con la DLL e impide cambiarla sin reiniciar R. El paquete Python `vmar-geoalgspa` usa ctypes. Ambos requieren el motor compilado. `R CMD check` sigue siendo estricto, con HF1.

## Catálogo plano completo

Tamaños en doubles. ID se interpreta en su protocolo, no globalmente. Las salidas y dominios específicos se detallan en `API.md`, `API_MP_F3_B.md`, `API_MP_F3_C.md`, `API_MP_F3_D.md`, `API_MP_F3_E.md` y `SPEC_GeoAlgSpa_1.0.0.md`.

### Protocolo A

| ID | Operación | a | b | salida | ABI |
|---:|---|---:|---:|---:|---:|
| 1 | `unit2` | 2 | 0 | 2 | 10000 |
| 2 | `unit3` | 3 | 0 | 3 | 10000 |
| 3 | `wedge2` | 2 | 2 | 1 | 10000 |
| 4 | `angle2` | 2 | 2 | 1 | 10000 |
| 5 | `cross3` | 3 | 3 | 3 | 10000 |
| 6 | `angle3` | 3 | 3 | 1 | 10000 |
| 7 | `project2` | 2 | 2 | 2 | 10000 |
| 8 | `project3` | 3 | 3 | 3 | 10000 |
| 9 | `skew3` | 3 | 0 | 9 | 10000 |
| 10 | `unskew3` | 9 | 0 | 3 | 10000 |
| 11 | `outer2` | 2 | 2 | 4 | 10000 |
| 12 | `outer3` | 3 | 3 | 9 | 10000 |
| 13 | `reframe2` | 4 | 2 | 4 | 10000 |
| 14 | `reframe3` | 9 | 9 | 9 | 10000 |
| 15 | `so2_from_angle` | 1 | 0 | 2 | 10000 |
| 16 | `so2_to_angle` | 2 | 0 | 1 | 10000 |
| 17 | `so2_compose` | 2 | 2 | 2 | 10000 |
| 18 | `so2_inverse` | 2 | 0 | 2 | 10000 |
| 19 | `so2_apply` | 2 | 2 | 2 | 10000 |
| 20 | `so2_to_matrix` | 2 | 0 | 4 | 10000 |
| 21 | `so2_from_matrix` | 4 | 0 | 2 | 10000 |
| 22 | `hamilton` | 4 | 4 | 4 | 10000 |
| 23 | `quat_conjugate` | 4 | 0 | 4 | 10000 |
| 24 | `quat_inverse` | 4 | 0 | 4 | 10000 |
| 25 | `quat_from_axis_angle` | 3 | 1 | 4 | 10000 |
| 26 | `quat_to_axis_angle` | 4 | 0 | 4 | 10000 |
| 27 | `quat_apply` | 4 | 3 | 3 | 10000 |
| 28 | `so3_compose` | 9 | 9 | 9 | 10000 |
| 29 | `so3_inverse` | 9 | 0 | 9 | 10000 |
| 30 | `so3_apply` | 9 | 3 | 3 | 10000 |
| 31 | `so3_diagnostics` | 9 | 0 | 3 | 10000 |
| 32 | `quat_normalize` | 4 | 0 | 4 | 10000 |
| 33 | `quat_compose` | 4 | 4 | 4 | 10000 |
| 34 | `quat_to_so3` | 4 | 0 | 9 | 10000 |
| 35 | `so3_to_quat` | 9 | 0 | 4 | 10000 |
| 36 | `so2_check` | 2 | 1 | 1 | 10000 |
| 37 | `so3_check` | 9 | 1 | 1 | 10000 |

### Protocolo B

| ID | Operación | a | b | salida | ABI |
|---:|---|---:|---:|---:|---:|
| 1 | `so2_hat` | 1 | 0 | 4 | 10000 |
| 2 | `so2_vee` | 4 | 0 | 1 | 10000 |
| 3 | `so3_hat` | 3 | 0 | 9 | 10000 |
| 4 | `so3_vee` | 9 | 0 | 3 | 10000 |
| 5 | `se2_hat` | 3 | 0 | 9 | 10000 |
| 6 | `se2_vee` | 9 | 0 | 3 | 10000 |
| 7 | `se3_hat` | 6 | 0 | 16 | 10000 |
| 8 | `se3_vee` | 16 | 0 | 6 | 10000 |
| 9 | `so2_exp` | 1 | 0 | 2 | 10000 |
| 10 | `so2_log` | 2 | 0 | 1 | 10000 |
| 11 | `so3_exp` | 3 | 0 | 9 | 10000 |
| 12 | `so3_log` | 9 | 0 | 3 | 10000 |
| 13 | `se2_exp` | 3 | 2 | 6 | 10000 |
| 14 | `se2_log` | 6 | 0 | 3 | 10000 |
| 15 | `se2_identity` | 1 | 0 | 6 | 10000 |
| 16 | `se2_compose` | 6 | 6 | 6 | 10000 |
| 17 | `se2_inverse` | 6 | 0 | 6 | 10000 |
| 18 | `se2_apply` | 6 | 2 | 2 | 10000 |
| 19 | `se2_adjoint` | 6 | 0 | 9 | 10000 |
| 20 | `se3_exp` | 6 | 2 | 14 | 10000 |
| 21 | `se3_log` | 14 | 0 | 6 | 10000 |
| 22 | `se3_identity` | 1 | 0 | 14 | 10000 |
| 23 | `se3_compose` | 14 | 14 | 14 | 10000 |
| 24 | `se3_inverse` | 14 | 0 | 14 | 10000 |
| 25 | `se3_apply` | 14 | 3 | 3 | 10000 |
| 26 | `se3_adjoint` | 14 | 0 | 36 | 10000 |
| 27 | `so2_adjoint` | 2 | 0 | 1 | 10000 |
| 28 | `so3_adjoint` | 9 | 0 | 9 | 10000 |
| 29 | `so2_ad` | 1 | 0 | 1 | 10000 |
| 30 | `so3_ad` | 3 | 0 | 9 | 10000 |
| 31 | `se2_ad` | 3 | 0 | 9 | 10000 |
| 32 | `se3_ad` | 6 | 0 | 36 | 10000 |
| 33 | `so2_jl` | 1 | 0 | 1 | 10000 |
| 34 | `so2_jr` | 1 | 0 | 1 | 10000 |
| 35 | `so3_jl` | 3 | 0 | 9 | 10000 |
| 36 | `so3_jr` | 3 | 0 | 9 | 10000 |
| 37 | `se2_jl` | 3 | 0 | 9 | 10000 |
| 38 | `se2_jr` | 3 | 0 | 9 | 10000 |
| 39 | `se3_jl` | 6 | 0 | 36 | 10000 |
| 40 | `se3_jr` | 6 | 0 | 36 | 10000 |

### Protocolo C

| ID | Operación | a | b | salida | ABI |
|---:|---|---:|---:|---:|---:|
| 1 | `motion` | 14 | 6 | 6 | 10000 |
| 2 | `force` | 14 | 6 | 6 | 10000 |
| 3 | `cross_motion` | 6 | 6 | 6 | 10000 |
| 4 | `cross_force` | 6 | 6 | 6 | 10000 |
| 5 | `inertia` | 13 | 0 | 36 | 10000 |
| 6 | `inertia_check` | 36 | 0 | 1 | 10000 |
| 7 | `inertia_reframe` | 14 | 36 | 36 | 10000 |
| 8 | `momentum` | 36 | 6 | 6 | 10000 |
| 9 | `energy` | 36 | 6 | 1 | 10000 |
| 10 | `power` | 6 | 6 | 1 | 10000 |

### Protocolo D

| ID | Operación | a | b | salida | ABI |
|---:|---|---:|---:|---:|---:|
| 1 | `project_line2` | 2 | 4 | 4 | 10000 |
| 2 | `project_line3` | 3 | 6 | 5 | 10000 |
| 3 | `project_segment2` | 2 | 4 | 4 | 10000 |
| 4 | `project_segment3` | 3 | 6 | 5 | 10000 |
| 5 | `project_plane2` | 2 | 4 | 4 | 10000 |
| 6 | `project_plane3` | 3 | 6 | 5 | 10000 |
| 7 | `lines2` | 4 | 4 | 6 | 10000 |
| 8 | `lines3` | 6 | 6 | 8 | 10000 |
| 9 | `segments2` | 4 | 4 | 5 | 10000 |
| 10 | `line_plane3` | 6 | 6 | 4 | 10000 |
| 11 | `planes3` | 6 | 6 | 7 | 10000 |
| 12 | `interp_so2` | 2 | 3 | 2 | 10000 |
| 13 | `interp_so3` | 9 | 10 | 9 | 10000 |
| 14 | `interp_se2` | 6 | 7 | 6 | 10000 |
| 15 | `interp_se3` | 14 | 15 | 14 | 10000 |
| 16 | `jac_line2` | 2 | 4 | 4 | 10000 |
| 17 | `jac_line3` | 3 | 6 | 9 | 10000 |
| 18 | `jac_segment2` | 2 | 4 | 4 | 10000 |
| 19 | `jac_segment3` | 3 | 6 | 9 | 10000 |
| 20 | `jac_plane2` | 2 | 4 | 4 | 10000 |
| 21 | `jac_plane3` | 3 | 6 | 9 | 10000 |
| 22 | `point_jacobian` | 18 | 0 | 18 | 10000 |
| 23 | `point_tangents3` | 18 | 27 | 12 | 10000 |
| 24 | `point_tangents6` | 18 | 54 | 21 | 10000 |
| 25 | `segment_pair2` | 4 | 4 | 6 | 10000 |
| 26 | `segment_pair3` | 6 | 6 | 8 | 10000 |
| 27 | `line_condition2` | 2 | 2 | 2 | 10000 |
| 28 | `line_condition3` | 3 | 3 | 2 | 10000 |
| 29 | `interp_quat` | 4 | 5 | 4 | 10000 |

### Protocolo E

| ID | Operación | a | b | salida | ABI |
|---:|---|---:|---:|---:|---:|
| 1 | `chain_compose` | 42 | 0 | 14 | 10000 |
| 2 | `chain_apply` | 42 | 3 | 3 | 10000 |
| 3 | `chain_jacobian` | 42 | 3 | 54 | 10000 |
| 4 | `chain_tangents3` | 45 | 63 | 12 | 10000 |
| 5 | `chain_tangents6` | 45 | 126 | 21 | 10000 |
| 6 | `chain_spatial` | 42 | 48 | 56 | 10000 |
| 7 | `chain_proximity` | 42 | 9 | 80 | 10000 |

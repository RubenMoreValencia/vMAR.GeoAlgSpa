# Catálogo de API — MP-F3-A (0.2.0 candidato)

Encabezado normativo: `include/vmar_geoalgspa/geoalgspa.h`. Se exportan 51 símbolos C23: 46 matemáticos (37 del bloque A y nueve preliminares conservados), cinco de transporte/API. Los nombres abreviados de la tabla se usan en Python `fundamental()` y R `geo_fundamentos()`. El tamaño lógico se expresa en doubles. Matrices por filas; cuaternión wxyz. Consulte el contrato matemático para dominios, tolerancias y límites.

| ID | Operación plana | Función C23 (`vmar_geo_` + sufijo) | a,b,salida | Significado |
|---:|---|---|---|---|
| 1 | `unit2` | `vec2_unit` | 2,0,2 | Vector unitario 2D |
| 2 | `unit3` | `vec3_unit` | 3,0,3 | Vector unitario 3D |
| 3 | `wedge2` | `vec2_wedge` | 2,2,1 | Producto exterior plano con signo |
| 4 | `angle2` | `vec2_signed_angle` | 2,2,1 | Ángulo orientado principal 2D |
| 5 | `cross3` | `vec3_cross` | 3,3,3 | Producto vectorial 3D |
| 6 | `angle3` | `vec3_angle` | 3,3,1 | Ángulo entre vectores 3D |
| 7 | `project2` | `vec2_project` | 2,2,2 | Proyección sobre dirección 2D |
| 8 | `project3` | `vec3_project` | 3,3,3 | Proyección sobre dirección 3D |
| 9 | `skew3` | `skew3` | 3,0,9 | Matriz antisimétrica 3×3 |
| 10 | `unskew3` | `unskew3` | 9,0,3 | Vector de una matriz exactamente antisimétrica |
| 11 | `outer2` | `tensor2_outer` | 2,2,4 | Producto diádico 2×2 |
| 12 | `outer3` | `tensor3_outer` | 3,3,9 | Producto diádico 3×3 |
| 13 | `reframe2` | `tensor2_reframe` | 4,2,4 | Tensor 2D y rotación unitaria SO2 |
| 14 | `reframe3` | `tensor3_reframe` | 9,9,9 | Tensor 3D y matriz SO3 |
| 15 | `so2_from_angle` | `so2_from_angle` | 1,0,2 | Ángulo → (c,s) |
| 16 | `so2_to_angle` | `so2_to_angle` | 2,0,1 | (c,s) → fase principal |
| 17 | `so2_compose` | `so2_compose` | 2,2,2 | Composición de SO2 |
| 18 | `so2_inverse` | `so2_inverse` | 2,0,2 | Conjugado de rotación SO2 |
| 19 | `so2_apply` | `so2_apply` | 2,2,2 | Acción de SO2 sobre vector 2D |
| 20 | `so2_to_matrix` | `so2_to_matrix` | 2,0,4 | SO2 → matriz 2×2 |
| 21 | `so2_from_matrix` | `so2_from_matrix` | 4,0,2 | Matriz 2×2 validada → SO2 |
| 22 | `hamilton` | `quat_hamilton` | 4,4,4 | Hamilton crudo no normalizado |
| 23 | `quat_conjugate` | `quat_conjugate` | 4,0,4 | Conjugado algebraico |
| 24 | `quat_inverse` | `quat_inverse` | 4,0,4 | Inverso algebraico |
| 25 | `quat_from_axis_angle` | `quat_from_axis_angle` | 3,1,4 | Eje y ángulo → orientación wxyz |
| 26 | `quat_to_axis_angle` | `quat_to_axis_angle` | 4,0,4 | Orientación wxyz → [eje,ángulo] principal |
| 27 | `quat_apply` | `quat_apply` | 4,3,3 | Acción de cuaternión sobre vector |
| 28 | `so3_compose` | `so3_compose` | 9,9,9 | Composición de matrices SO3 |
| 29 | `so3_inverse` | `so3_inverse` | 9,0,9 | Inversa por transposición |
| 30 | `so3_apply` | `so3_apply` | 9,3,3 | Acción de SO3 sobre vector |
| 31 | `so3_diagnostics` | `so3_diagnostics` | 9,0,3 | [residuo máximo Gram,det,|det−1|] |
| 32 | `quat_normalize` | `quat_normalize` | 4,0,4 | Normalización y hemisferio de orientación |
| 33 | `quat_compose` | `quat_multiply` | 4,4,4 | Composición de orientaciones (unitaria) |
| 34 | `quat_to_so3` | `quat_to_so3` | 4,0,9 | Cuaternión → SO3 |
| 35 | `so3_to_quat` | `so3_to_quat` | 9,0,4 | SO3 → cuaternión |
| 36 | `so2_check` | `so2_check` | 2,1,1 | Chequeo con epsilon; resultado 1 si OK |
| 37 | `so3_check` | `rotation_check` | 9,1,1 | Chequeo con epsilon; resultado 1 si OK |

## Operaciones históricas de B conservadas (no cierre B)

`vmar_geo_so3_exp`, `vmar_geo_so3_log`, `vmar_geo_se3_identity`, `vmar_geo_se3_compose`, `vmar_geo_se3_inverse`, `vmar_geo_se3_apply`, `vmar_geo_se3_exp`, `vmar_geo_se3_log`, `vmar_geo_se3_adjoint`. Los IDs y formato del transporte histórico `vmar_geo_bridge` se conservan (ver `historical/0.1.0/API.md`); no usarlo como API estable final.

## Transporte A

- `vmar_geo_a_abi()` devuelve 10000 para el protocolo experimental A.
- `vmar_geo_a_sizes(op, counts[3])`: tamaños lógicos de a, b y salida.
- `vmar_geo_a_eval(op,a,ac,b,bc,out,oc)`: longitudes de a y b exactas, capacidad de salida >= lógica, b puede ser NULL si bc=0. Solo modifica componentes lógicas si OK.
- `vmar_geo_a_bridge(...)`: adaptador R `.C`, cuentas enteras de 32 bits y estado explícito.
- `vmar_geo_bridge(...)`: adaptador histórico, no sustituye las validaciones del nuevo transporte A.

## Estados

| Valor | Estado | Interpretación |
|---:|---|---|
| 0 | OK | Salida confirmada |
| 1 | ARGUMENT | Argumento, puntero requerido, operación o tolerancia inválidos |
| 2 | NONFINITE | Entrada o resultado no finito (incluye rutas históricas) |
| 3 | FRAME | Marcos incompatibles |
| 4 | GEOMETRY | Geometría inválida, dirección cero, reflexión o deriva |
| 5 | NUMALG | Estado de dependencia no mapeado |
| 6 | RANGE | Resultado/intermedio fuera de rango binary64 en rutas A |
| 7 | ENV | Entorno de punto flotante no admitido |
| 8 | CAPACITY | Longitudes o capacidades incompatibles |

No se corrigen matrices inválidas ni se sustituye NumAlg con otro motor. Los cinco símbolos de transporte no son operaciones matemáticas adicionales.

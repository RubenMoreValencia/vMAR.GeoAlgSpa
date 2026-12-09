# MP-F3-D — Catálogo FFI

Protocolo D 10000 independiente de A/B/C. Matrices por filas. Todos los tamaños son doubles; `a,b` exactos, salida capacidad mínima. Estado nativo 0=éxito, ver enum del encabezado.

| ID | Operación | a | b | salida |
|---:|---|---:|---:|---:|
| 1 | `project_line2` | 2 | 4 | 4 |
| 2 | `project_line3` | 3 | 6 | 5 |
| 3 | `project_segment2` | 2 | 4 | 4 |
| 4 | `project_segment3` | 3 | 6 | 5 |
| 5 | `project_plane2` | 2 | 4 | 4 |
| 6 | `project_plane3` | 3 | 6 | 5 |
| 7 | `lines2` | 4 | 4 | 6 |
| 8 | `lines3` | 6 | 6 | 8 |
| 9 | `segments2` | 4 | 4 | 5 |
| 10 | `line_plane3` | 6 | 6 | 4 |
| 11 | `planes3` | 6 | 6 | 7 |
| 12 | `interp_so2` | 2 | 3 | 2 |
| 13 | `interp_so3` | 9 | 10 | 9 |
| 14 | `interp_se2` | 6 | 7 | 6 |
| 15 | `interp_se3` | 14 | 15 | 14 |
| 16 | `jac_line2` | 2 | 4 | 4 |
| 17 | `jac_line3` | 3 | 6 | 9 |
| 18 | `jac_segment2` | 2 | 4 | 4 |
| 19 | `jac_segment3` | 3 | 6 | 9 |
| 20 | `jac_plane2` | 2 | 4 | 4 |
| 21 | `jac_plane3` | 3 | 6 | 9 |
| 22 | `point_jacobian` | 18 | 0 | 18 |
| 23 | `point_tangents3` | 18 | 27 | 12 |
| 24 | `point_tangents6` | 18 | 54 | 21 |
| 25 | `segment_pair2` | 4 | 4 | 6 |
| 26 | `segment_pair3` | 6 | 6 | 8 |
| 27 | `line_condition2` | 2 | 2 | 2 |
| 28 | `line_condition3` | 3 | 3 | 2 |
| 29 | `interp_quat` | 4 | 5 | 4 |

## Formatos

- Proyecciones y Jacobianos: a=punto; b=origen,dirección (línea), extremos (segmento), origen,normal (plano). Salida proyección `[q,t,distancia]`; t es coeficiente de dirección original (o normal original), para segmento se limita a [0,1]. Jacobianos de q respecto de a: n×n.
- lines: a=origen A,dirección A; b=origen B,dirección B. Salida `[clase,qA,qB,distancia]`. Para degenerada/indeterminada, los demás campos son cero y no válidos.
- segments2: dos extremos por entrada; salida `[clase,p,q]`, p=q si única; para superposición orientada de a hacia b. Otros campos no válidos salvo clases 1,5.
- line_plane3 y planes3: pares origen,dirección/normal; salida clase y punto, o clase, punto y dirección unitaria. Campos no válidos si clase distinta de 1.
- interp: a=grupo inicial; b=grupo final seguido de t; formatos de B, t en [0,1].
- point_jacobian/tangents: a=pose SE3(14),p(3),right(1: derecha;0: izquierda); b vacío para Jacobiano, 3 o 6 filas [w,v,dp] para tangentes. Salida Jacobiano 3×6, o valor y 3/6 planos tangentes de longitud 3. C tipado admite k=1..16.

Clases: 1 única, 2 paralela, 3 coincidente, 4 disjunta, 5 superpuesta, 6 degenerada, 7 indeterminada. No equivalen a los estados de error C23.

- segment_pair2/3: dos extremos por entrada; salida `[clase,qA,qB,distancia]`, un par de testigos más cercanos, también válido para clase 6 (segmento punto). Clase 7 no ofrece testigos. En clase 5 no devuelve toda la región de superposición.
- line_condition2/3: direcciones, salida `[abs(sin(ángulo)), rango]` con rango 0 paralelo exacto en binary64, 1 próximo al paralelismo, 2 regular. Dirección nula es error geométrico.
- interp_quat: cuaterniones wxyz, b incluye t; se normaliza y devuelve representación canónica según A.

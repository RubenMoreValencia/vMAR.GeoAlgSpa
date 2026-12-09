# Contrato matemático y computacional — MP-F3-A (candidato 0.2.0)

**Filosofía DSNeuralRNAS · vMAR.GeoAlgSpa · Rubén Alexander More Valencia.**

## 1. Autoridad y alcance

Se aplica D04 C-001–C-013, CT01–CT06, CT09–CT11 y CT14 del Plan Maestro; las convenciones CT05–CT06 se recuperaron de D06_contratos.csv y del documento maestro de continuidad del 08/12/2026 (pp. 5, 7, 9–10, 22). El texto literal completo de SPEC-01 no se recuperó. Los contratos por operación siguientes son decisiones candidatas del bloque A; no se afirma ratificación retroactiva del Plan Maestro. MP-F3-B–D amplían los contratos, sin reabrir MP-F0–F2.

## 2. Representaciones, unidades y propiedad

- C23, IEEE-754 binary64, redondeo al más cercano con empate a par, subnormales habilitados, sin fast-math. La comprobación del entorno numérico se reutiliza mediante NumAlg. No se cambia el modo de redondeo del llamador.
- Vectores columna, matrices C23 empaquetadas por filas. Rotación activa, sistema de mano derecha. Ángulos en radianes. SI como convención de dominio; la API A no lleva una tabla de unidades: el consumidor debe suministrar cantidades compatibles. Los productos y tensores conservan las unidades correspondientes a sus operandos; las orientaciones son adimensionales.
- `T_AB` lleva coordenadas B a A. En operaciones A de rotaciones/tensores sin ID de marco, el llamador garantiza que los marcos sean compatibles. La pose SE(3) histórica conserva IDs `uint32_t` positivos y comprobación de composición; la formalización completa de marcos se realiza en B.
- Cuaternión orden `w,x,y,z`. Twist histórico `omega,v`; wrench previsto `momento,fuerza`. La dualidad de potencia se valida en C, no se declara cerrada en A.
- NumAlg es propietario del álgebra general. GeoAlgSpa posee las especializaciones geométricas. La aritmética NumAlg se utiliza efectivamente, no mediante NumPy/SciPy ni mediante una copia de su código.

## 3. Fundamentos vectoriales

Normalización no nula en 2D, 3D y cuatro componentes para cuaterniones: `s=max_i |a_i|`, `u=a/s`, `a_hat=u/||u||_2`. La norma se calcula con NumAlg. Esta composición evita exigir que la norma no escalada sea representable; por ejemplo, cuatro componentes `DBL_MAX` y cuatro `DBL_TRUE_MIN` producen cuaternión unitario. Se rechaza el vector cero para normalización/ángulo/dirección de proyección. Se admiten subnormales y pérdida de componentes por redondeo cuando el resultado no es representable.

- Producto plano `a ∧ b = a_x b_y - a_y b_x`.
- Producto vectorial `a × b` con orientación dextrógira. Cada componente se formula como un producto interno de dos términos y usa la reducción diádica exacta de NumAlg. Por ello se puede cancelar un par de productos que individualmente excederían binary64. La salida representa el redondeo de cada componente exacta para entradas binary64; si una componente final excede el rango se devuelve error sin confirmar ninguna.
- Ángulo orientado 2D `atan2(a_hat ∧ b_hat, a_hat·b_hat)` en `(-pi,pi]` (el corte negativo se representa con `+pi`). Ángulo 3D `atan2(||a_hat × b_hat||, a_hat·b_hat)` en `[0,pi]`. No usar `acos` como única medida cerca de los extremos.
- Proyección a una recta por el origen, `P_d(a)=(a·d_hat)d_hat`. Se acepta `a=0`; la dirección debe ser no nula. Si el escalar intermedio `a·d_hat` no cabe en binary64, se utiliza explícitamente `a/maxabs(a)` y se reconstruye cada componente mediante mantisas/exponentes separados; no se sustituye el motor. No se afirma redondeo correcto universal de la proyección.
- `skew3(a)=[[0,-az,ay],[az,0,-ax],[-ay,ax,0]]`. Se cumple `[a]_x b = a×b`. La inversa `unskew3` exige antisimetría exacta y diagonal cero; los ceros con signo comparan iguales. No proyecta una matriz arbitraria hacia el álgebra.

## 4. Tensores euclidianos de segundo orden

`outer_n(a,b) = a b^T`, con NumAlg `vmar_na_outer`, para n=2 o 3. `reframe_n(T,R_AB)=R_AB T R_AB^T`, con `vmar_na_transpose` y dos `vmar_na_gemm`. Para marcos ortonormales, esta es la transformación de componentes de un tensor de segundo orden. Se valida la rotación y se preserva el significado de las componentes, no se efectúan cambios curvilíneos generales, cálculo tensorial de orden arbitrario ni transformaciones de inercia espacial en A. Una matriz tensorial arbitraria no tiene que ser simétrica. Puede producirse error explícito si un producto intermedio no es representable.

## 5. SO(2) y representación compleja/polar

`r=(c,s)` representa `c+i*s`, `c^2+s^2=1`. `R=[[c,-s],[s,c]]`; el ángulo escalar es la fase. Se construye con `cos(theta),sin(theta)` y normalización escalada. La composición y la acción sobre un vector plano se calculan mediante `vmar_na_ad_layout` / `vmar_na_ad_run` con request `{VMAR_AD_GEMM,1,1,1,-1,1}`: contexto complejo `i^2=-1`, dos planos contiguos. Se usa el producto estructurado exacto del motor, sin duplicar aritmética compleja. La composición normaliza explícitamente el resultado; la acción utiliza el representante validado; el inverso de una rotación unitaria es el conjugado `(c,-s)`.

`so2_check` comprueba finitud y `|c^2+s^2-1|<=epsilon`, con `0<epsilon<=1e-4`. Las operaciones que requieren rotación usan `epsilon=1e-9`. `so2_from_matrix` exige patrón de SO(2), Gram próximo a I y determinante próximo a +1, con esa tolerancia. Solo después de aceptar la entrada se promedian las entradas redundantes y se normaliza; no se corrigen matrices fuera de la tolerancia. Se rechazan reflexiones. La fase principal se representa en `(-pi,pi]`; no se promete continuidad global en el corte. La precisión de `libm` para argumentos trascendentes, incluida reducción de argumentos muy grandes, no equivale a exactitud de fase física.

## 6. Cuaterniones: dos operaciones diferenciadas

Para `q=(w,u)` y `p=(t,v)`, el **Hamilton algebraico** es `q p = (w t - u·v, w v + t u + u×v)`. No es conmutativo. `vmar_geo_quat_hamilton` admite el cuaternión cero, no normaliza y no canoniza signo. Cada componente usa una reducción exacta de cuatro términos en NumAlg, con redondeo final; el exceso de rango de una componente es error atómico.

- Conjugado `q*=(w,-u)`, sin cambiar magnitud ni hemisferio.
- Inverso algebraico `q^(-1)=q*/||q||^2`, no nulo, usando escala máxima: `z=q/s`, `q^(-1)=conj(z)/(z·z)/s`. No se garantiza redondeo exacto del cociente ni representabilidad de todo inverso; si desborda se devuelve RANGE.
- Normalización de orientación: escalamiento como en §3 y hemisferio determinista, el primer componente no nulo de wxyz es positivo; ceros de salida se canonizan a +0. `q` y `-q` producen la misma orientación. No se usa este convenio para álgebra cruda.
- La función histórica `vmar_geo_quat_multiply` conserva su significado de **composición de orientaciones**: normaliza ambos operandos, llama a Hamilton y normaliza/canoniza el resultado. De esta forma puede componer representantes con escala extrema sin exigir que su producto algebraico crudo sea representable. Los operandos deben ser no nulos.
- Eje-ángulo: `q=(cos(theta/2), sin(theta/2) axis_hat)`; eje no nulo. Conversión inversa principal `theta=2 atan2(||u||,w)` en `[0,pi]`; para identidad, eje convencional `(1,0,0)`. Alrededor de pi se evalúa la orientación reconstruida, no se fuerza una continuidad global de signos.
- Conversión de y hacia matrices SO(3) y acción sobre vectores; `R(qp)=R(q)R(p)` para composición activa y representantes válidos. La conversión desde matriz usa validación y selección por traza/diagonal dominante, con normalización final.

## 7. SO(3): diagnóstico, composición, inversa y acción

`SO(3)={R∈R^(3×3):R^T R=I, det(R)=+1}`. `vmar_geo_so3_diagnostics` devuelve `orthogonality_max=max_ij |(R^T R-I)_ij|`, `determinant`, `determinant_error=|det-1|`. Gram se evalúa mediante NumAlg; el determinante especializado de 3×3 se obtiene de un producto triple de filas (producto vectorial y dot). No se promete un determinante general correctamente redondeado, ya que los menores se redondean. Diagnostica reflexiones y matrices finitas inválidas cuando los intermedios son representables.

`rotation_check` exige finitud, tolerancia `0<epsilon<=1e-4`, y ambos residuos dentro de ella. Para operaciones de orientación se emplea `1e-9`. `compose(A,B)=A B`, `inverse(R)=R^T`, `apply(R,a)=Ra`. Las dos primeras comprueban la salida: ante una deriva superior a la tolerancia se devuelve GEOMETRY, sin reortogonalización automática. No confundir una matriz aceptada numéricamente con un elemento exacto del grupo.

## 8. Memoria, API y errores

No hay malloc, VLA, cachés ni estado mutable global en el código operacional GeoAlgSpa. Los tamaños especializados son fijos. Los auxiliares NumAlg reciben workspace local separado (hasta 9 doubles para cada llamada GEMM/GEMV/outer/transpose geométrica, 2 doubles para producto complejo). Esta cifra es workspace explícito del llamador por operación elemental, no el consumo total de stack de NumAlg ni RSS. Buffers del llamador válidos y alineados; se admiten entradas que se solapan entre sí y alias exacto entrada/salida mediante staging. No se garantiza solapamiento parcial arbitrario. La API plana A consulta las longitudes y valida las entradas de tamaño lógico y capacidad de salida; solo escribe las componentes lógicas. Los punteros de metadatos/estado del adaptador R se suministran disjuntos. No se intenta validar punteros arbitrarios.

Los estados 0–5 históricos se conservan. Se añaden 6 RANGE, 7 ENV, 8 CAPACITY. `NUMALG` (5) conserva errores de dependencia no mapeados. La salida se confirma solo con OK. Un estado OK no es certificado de exactitud geométrica universal. Las operaciones de reducción cruda especificadas heredan redondeo exacto por componente, no las composiciones de normas, inversas, tensores o trigonometría.

API C23 pública en `include/vmar_geoalgspa/geoalgspa.h`. FFI A experimental `10000` separada de la interfaz histórica, con 37 IDs y buffers planos; no se pasan structs C a R/Python. R y Python llaman al motor instalado. No se promete ABI final, acceso por red, GPU ni dependencia de Colab.

## 9. Frontera con MP-F3-B y siguientes

SO(3) exp/log, SE(3) y adjunto del candidato 0.1.0 se preservan y se someten a regresión, pero no constituyen cierre de B. SE(2), Jacobianos de Lie, contratos de corte, estabilidad de exp/log con magnitudes extremas, marcos completos, dualidad de potencia, inercia espacial, interpolación y tangentes múltiples se atienden conforme a B–D. La diferenciación general y la optimización no se duplican aquí. No se ha implementado dinámica de sistemas articulados. Véase `TRAZABILIDAD_MP_F3_A.csv` y `CONTINUIDAD_MP_F3.md`.

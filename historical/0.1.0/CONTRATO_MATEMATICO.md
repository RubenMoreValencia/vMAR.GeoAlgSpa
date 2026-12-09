# Contrato matemático 0.1.0 — GeoAlgSpa, candidato MP-F3

## Definiciones y separación

`SO(3)={R ∈ R^(3×3) | R^T R=I, det(R)=1}`. `SE(3)={T=[R,p;0,1] | R∈SO(3),p∈R³}`. Se usan transformaciones **activas** y coordenadas **columna**: `x_A=R_AB*x_B+p_AB`. `T_AB T_BC=T_AC`. Todos los marcos son identificadores `uint32` no nulos. No se ha habilitado un modelo de marcos tipado a nivel del compilador. No se comparan marcos para rotaciones SO3 sueltas, solo para poses SE3.

La representación binaria en C de SO3 usa `double[9]` en orden por filas, y la pose contiene rotación, traslación y dos identificadores de marco. La FFI usa `double[12] = R(row-major) + p[3]`. En R, la matriz normal 3×3 se convierte explícitamente al mismo orden.

Cuaternión `q=[w,x,y,z]`: q y -q designan idéntica rotación; normalización y hemisferio se canonizan sin suponer que la suma es un vector normalizado automáticamente. La multiplicación es de Hamilton, conserva el orden de la composición `R(q_a q_b) = R(q_a)R(q_b)` para las convenciones de esta versión.

## Exp/log de SO(3)

Sea `Ω=[ω]×`, `θ=||ω||`. La representación exponencial es

`Exp(Ω) = I + (sin θ/θ)Ω + ((1−cos θ)/θ²)Ω²`.

Para `θ→0`, se usan las expansiones `sin θ/θ = 1−θ²/6+θ⁴/120` y `(1−cos θ)/θ² = 1/2−θ²/24+θ⁴/720`. La función log usa la ruta de cuaterniones normalizados y devuelve un vector de rotación del ramo principal con `0≤θ≤π`; no ofrece continuidad global en los cortes del logaritmo.

La comprobación SO3 exige entradas finitas, ortogonalidad y determinante cercano a +1, con epsilon explícito acotado a `(0,1e−4]`. Las operaciones de pose emplean `epsilon=1e−9`. No se reortogonaliza silenciosamente una matriz defectuosa.

## Exp/log de SE(3)

**Orden temporal de representación del candidato:** `ξ=[ω,v]`, con ω en radianes y v componente lineal. Sea `J(ω)=I+B[ω]×+C[ω]×²`, `B=(1−cos θ)/θ²`, `C=(θ−sin θ)/θ³`.

`Exp_SE3(ξ)=[ Exp_SO3(ω), J(ω)v ; 0,1 ]`.

En la inversa `Log_SE3(T)=[ω,J(ω)^{-1}p]`, donde

`J^{-1}= I − [ω]×/2 + D[ω]×²`, `D=(1−(θ/2)cot(θ/2))/θ²`.

Aproximaciones cerca de cero: `B≈1/2−θ²/24+θ⁴/720`, `C≈1/6−θ²/120+θ⁴/5040`, `D≈1/12+θ²/720+θ⁴/30240`.

El adjunto espacial para `[ω,v]` se escribe

`Ad_T = [[R,0],[ [p]× R,R ]]`.

Esto respeta la fórmula `hat(Ad_T ξ)= T hat(ξ) T^(-1)` para la convención definida. Se excluye por ahora el adjunto dual de fuerzas, y no se afirma soporte de espacialización física completo.

## Dependencias C23

Se llama realmente a `vmar_na_norm_l2`, `vmar_na_gemm`, `vmar_na_gemv` y `vmar_na_transpose` de NumAlg 1.2.0. El producto cruz, el mapa skew, Hamilton, los coeficientes de Lie, la validación de SO3 y el chequeo de marcos son **especializaciones geométricas** y no sustituyen álgebra lineal general.

No se ha implementado diferenciación de Lie por bloques en 0.1.0, aunque NumAlg provea primitives duales. La siguiente ampliación debe probar JVP de Exp/Log y considerar el corte en π antes de utilizar los derivadores existentes.

## Atomicidad, errores y alcance

El error es explícito: `ARGUMENT`, `NONFINITE`, `FRAME`, `GEOMETRY` o `NUMALG`. En error la salida no cambia. No hay malloc, caché global ni VLA dentro del núcleo. El cálculo no incluye matrices de tamaño arbitrario: trabaja sobre 3×3, 3 y 6, y por ello solo requiere buffers fijos de workspace para las operaciones llamadas.

En la FFI `bridge`, el llamador proporciona arreglos separados de entrada `a[12]`, `b[12]`, salida `out[36]`, `frames[4]` y `status`. Solo el estado de error puede cambiar si hay fallo. A través de C23 directo se aceptan entradas/salidas exactamente superpuestas debido a la escritura diferida; no se ha prometido soporte de superposiciones parciales arbitrarias de buffers FFI.

Se usa `double` con los requisitos de NumAlg, compile flags `-fno-fast-math -ffp-contract=off`; la aritmética elemental de Lie trigonométrica se evalúa con `libm`. Las validaciones numéricas documentadas son observacionales, **no certificaciones universales** ni pruebas físicas.

## Nota sobre autoridad de las convenciones

El documento de transferencia y la matriz rectora D04 identifican campos normativos que necesitan contrato, pero no proporcionan una ratificación inequívoca de todos los valores concretos. Por tanto `[ω,v]`, `[w,x,y,z]` y la elección de marcos constituyen **una convención implementada candidata que debe reconciliarse con el Plan Maestro original antes de estabilizar la API**. No se modifican contratos NumAlg ni decisiones históricas.

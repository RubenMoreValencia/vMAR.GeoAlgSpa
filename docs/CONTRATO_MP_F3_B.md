# Contrato científico y computacional MP-F3-B · 0.3.0 candidato

## Alcance y continuidad

Complementa el contrato A (`historical/0.2.0/docs/CONTRATO_MATEMATICO.md`). Conserva sus firmas y representaciones. Las decisiones de este documento son candidatas. El Plan Maestro fija CT05–CT06, propiedad geométrica y aceptación SPEC-01; no se ha recuperado la especificación literal completa SPEC-01. Las convenciones y el catálogo definitivo siguen sujetos a ratificación. No se altera NumAlg ni se crea un motor algebraico alternativo.

## Convenciones

- SI y radianes, rotaciones activas de mano derecha, vectores columna y matrices almacenadas por filas.
- T_AB transforma coordenadas de B a A. T_AB T_BC = T_AC. La composición rechaza marcos incompatibles; la inversa intercambia origen y destino. Un ID no nulo identifica un marco, no certifica existencia física; el consumidor es responsable del registro externo, unidades y tiempo.
- SO2 = complejo unitario (c,s); SO3 = matriz 3x3; cuaterniones wxyz cuando se usa la API de A. SE2 = (SO2, p2, IDs), SE3 = (SO3, p3, IDs). Los twists usan parte angular primero: SE2 [theta,vx,vy], SE3 [wx,wy,wz,vx,vy,vz]. No son coordenadas cartesianas globales de posición.
- Hat(x) y vee(X) son operadores inversos de las representaciones exactas: SO2 2x2 antisimétrica, SO3 3x3 antisimétrica, SE2 3x3 con última fila cero y SE3 4x4 con última fila cero. Vee rechaza matrices que no cumplan exactamente esas estructuras. +0 y -0 comparan iguales. No hay proyección implícita.

## Exponencial, logaritmo y adjunto

Para J=[[0,-1],[1,0]], SE2: R=exp(theta J), p=[sinc(theta) I + ((1-cos(theta))/theta) J] v. El log usa atan2 y la inversa analítica de la matriz de traslación en la rama principal. La evaluación usa series cerca de cero y 2 sin²(theta/2) fuera de esa región. SO3 usa Rodrigues con eje escalado para evitar potencias innecesariamente grandes, serie cerca de cero y 2 sin²(theta/2); SE3 usa J_SO3 v, con producto NumAlg, y log mediante J_SO3 inversa en rama principal. Las series y fórmulas se eligen en |theta| < 1e-4 (SE2) o theta < 1e-3 (SO3/SE3). SO2/SE2 log usa atan2 en [-pi,pi]; SO3/SE3 usa la rama principal mediante cuaternión canónico. En pi no se promete unicidad de coordenadas. Para rotaciones no principales se contrasta exp(log(T))=T, no log(exp(x))=x.

Ad_T x = vee(T hat(x) T^-1); ad_x y = vee([hat(x),hat(y)]). SO2 Ad=1 y ad=0; SO3 Ad=R y ad=hat(w). SE2, orden angular-lineal, Ad=[1 0 0; py c -s; -px s c], ad=[0 0 0; vy 0 -theta; -vx theta 0]. SE3 Ad=[R 0; hat(p)R R], ad=[hat(w) 0; hat(v) hat(w)]. No confundir Ad con la transformación dual de fuerza: ésta y la dualidad de potencia corresponden a MP-F3-C.

## Jacobianos de Lie

J_l(x)=phi1(ad_x)=sum_{k>=0} ad_x^k/(k+1)!; J_r(x)=J_l(-x). Convención: D exp(x)[d] exp(-x) = hat(J_l(x)d), y exp(-x) D exp(x)[d] = hat(J_r(x)d). La evaluación usa escala de la magnitud angular hasta <=0.5, 20 términos de Taylor, E=I+A phi1(A), y duplicación phi1(2A)=(I+E)phi1(A)/2; E se eleva al cuadrado cuando se necesita. Los productos matriciales utilizan GEMM de NumAlg. Las partes traslacionales de ad aparecen linealmente en sus potencias (no se presupone una cota universal de error por magnitud).

**Dominio candidato de los Jacobianos:** norma angular <= 2*pi (incluye la primera singularidad de SO3/SE2/SE3); fuera del intervalo se retorna ERR_RANGE incluso en SO2, por una política uniforme de esta versión. Exp/log admiten ángulos no principales representables según sus contratos; el límite de los Jacobianos no limita exp. No se promete inversa de Jacobianos en esta entrega. La API calcula J aun en la singularidad, no promete rango completo. No se amplía a todo ángulo ni se certifican valores extremos de traslación; desbordamientos intermedios pueden producir error explícito aun cuando alguna formulación alternativa fuera representable. La tolerancia de validación se aplica a los escenarios del protocolo, no constituye una cota universal.

## API/FFI y errores

API C23 tipada: siete operaciones SE2, dos adjuntos SO2/SO3 y cuatro funciones genéricas Lie (hat, vee, ad, Jacobiano). Además, las funciones históricas SO2/SO3/SE3 conservan sus firmas. Protocolo B separado, ABI experimental 10000, cuatro símbolos de transporte (abi, sizes, eval, bridge). Catálogo B de 40 IDs en API_MP_F3_B.md. No cruza structs privados: IDs de marco uint32 se representan exactamente como doubles positivos enteros en el formato plano. La interfaz R usa .C con tamaños de 32 bits; B admite todo uint32 por el formato plano, sin cambiar el contrato legado de marcos de A.

Entradas finitas y alineadas; capacidades en doubles; longitud lógica exacta de entrada y capacidad mínima de salida. Se exige el contrato de entorno binary64 de NumAlg. Punteros válidos y capacidad real son responsabilidad del llamador. Validación geométrica en poses con tolerancia 1e-9. Las salidas se calculan en temporales y se confirman al final: no se cambia la salida en error ni se toca padding. Alias exacto permitido; no se garantiza alias parcial arbitrario ni solapamiento de parámetros de control con buffers. No se utiliza memoria dinámica en las nuevas rutinas. Estados de error del encabezado histórico: ARGUMENT, NONFINITE, FRAME, GEOMETRY, NUMALG, RANGE, ENV, CAPACITY. Se conserva el comportamiento legado cuando no se modifican operaciones. No se promete estabilidad del ABI final 1.0.0.

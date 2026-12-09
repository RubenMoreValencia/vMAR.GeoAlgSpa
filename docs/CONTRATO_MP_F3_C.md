# Contrato matemático y computacional MP-F3-C — candidato 0.4.0

Continúa CT05/CT06, C-019/C-020/C-021 de D04. SPEC-01 literal sigue pendiente de recuperación. C23 único motor; NumAlg 1.2.0 para producto escalar, GEMM/GEMV, etc. Los IDs C01–C08 son bloques de implementación, no reemplazan identificadores del Plan Maestro.

## Convenciones y fórmulas

T_AB=(R,p) transforma coordenadas B→A; p es origen B expresado en A. Movimiento V=[omega,v], fuerza F=[momento,f]. Matrices por filas, SI y radianes. X=Ad_T=[R 0; [p]x R R], D=Ad_(T^-1)^T=X^(-T). V_A=XV_B, F_A=DF_B. Se preserva V^T F. Los vectores/matrices sin etiqueta se entienden expresados en el marco de origen; el llamador garantiza unidades, marco y tiempo. Los IDs de pose se validan; no se infiere identidad física a partir de un ID.

ad_V=[ [omega]x 0; [v]x [omega]x ]; producto de movimiento ad_V W, de fuerza -ad_V^T F. Ambos son acciones bilineales, no integradores de movimiento. El operador de movimiento explícito ya está en B (se3_ad).

Masa m>0; centro de masa c; tensor central Ic simétrico físico. I=[Ic+m K K^T, m K; m K^T,m Id3], K=[c]x. Se verifica simetría y semidefinitud de S=trace(Ic)/2 Id3-Ic mediante menores principales de S escalada y desplazada por tolerancia. Ic=0 es admisible (masa puntual). Masa cero/negativa no es parte de este contrato; casos físicamente inválidos se rechazan. El criterio candidato es aproximado, no certificación exacta de realizabilidad material. En la reconstrucción de Ic desde I se admite pérdida por cancelación relativa al tensor respecto del origen. Inercias casi degeneradas, rangos extremos y escalas heterogéneas requieren un banco reforzado; no se garantiza decisión exacta cerca de la frontera. Intermedios no representables pueden ser rechazados aunque exista una representación alternativa.

I_A=D I_B D^T; h=I V; E=V^T h/2; P=V^T F. No se construye una inversa matricial general: D se obtiene del adjunto de la pose inversa. El motor compone operaciones de NumAlg; matrices y vectores temporales de dimensión fija. El chequeo de I requiere estructura de bloques, masa positiva, skew y simetría con tolerancia 1e-12; se comprueba Ic reconstruido. No confundir una aprobación numérica con una certificación física del cuerpo. No hay dinámica, contacto o integración temporal aquí.

## Contrato computacional

Entrada finita, punteros no nulos (excepto segunda entrada de FFI cuando longitud cero), capacidades según catálogo, frame IDs positivos uint32; sin malloc en el motor. Salida staged, no se modifica en error; alias exacto admitido cuando la forma es compatible. Precisión binary64, entorno NumAlg. En errores de geometría retorna 4, no finitud 2, capacidad 8, rango 6 (o código NumAlg traducido). C ABI 10000 independiente de A/B; los tamaños de salida se consultan antes de ejecutar. Vectores y matrices de inercia no portan IDs; el llamador los asocia al marco adecuado.

## Interoperabilidad R01 y R02

Se preservan las APIs R A/B; las cadenas ejecutables no ASCII usan escapes Unicode; comentarios/roxygen y Rd mantienen español UTF-8. El nuevo adaptador C propio del paquete registra cuatro rutinas .C y una .Call (R_registerRoutines, R_useDynamicSymbols(FALSE), R_forceSymbols(TRUE)). geo_abrir resuelve símbolos del motor externo y entrega punteros de función al adaptador, que comprueba las ABI A/B/C y delega. No hay motor duplicado. Mantener cargado el motor externo durante la vida del paquete; reiniciar R para cambiar ruta/versión; no llamar dyn.unload manualmente. El archivo src/adapter.c requiere compilación con R CMD INSTALL; source() de archivos R individuales no soportado a partir de 0.4.0. Correcciones implementadas por revisión estática; no se ha compilado ni ejecutado R en este entorno. No se ocultan advertencias ni se flexibiliza Status: OK.

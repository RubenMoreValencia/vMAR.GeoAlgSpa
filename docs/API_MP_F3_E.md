# API MP-F3-E (0.6.0 candidato)

C23: `#include <vmar_geoalgspa/integration.h>` o `geoalgspa.h`. Cinco funciones tipadas: `vmar_geo_chain_compose`, `vmar_geo_chain_tangents`, `vmar_geo_chain_jacobian`, `vmar_geo_chain_spatial`, `vmar_geo_chain_proximity`. Firmas y capacidades en el encabezado; n=1..16, k=1..16, marco CT05/06. Las cuatro funciones de transporte `vmar_geo_e_abi/sizes/eval/bridge` son nuevas; E ABI 10000. Estados heredados 0..8.

## FFI E de tres poses
`P` representa concatenación de T_AB,T_BC,T_CD, cada una `[R(9 fila mayor),q(3),destino,origen]` (14 doubles). `x` último origen; `V,F` angular primero; `I` fila mayor; `D` filas de 21: xi_1(6),xi_2(6),xi_3(6),dp(3). xi_i perturbación derecha. a y b deben tener longitud exacta; capacidad oc al menos la indicada. b=NULL sólo si bc=0. Salidas sin encabezados privados ni punteros.

| ID | Nombre | a | b | salida | Significado |
|---|---|---|---|---:|---|
| 1 | chain_compose | P(42) | vacío | 14 | T_AD |
| 2 | chain_apply | P(42) | x(3) | 3 | y |
| 3 | chain_jacobian | P(42) | x(3) | 54 | J 3x18 por filas |
| 4 | chain_tangents3 | P,x(45) | D(63) | 12 | y, tres dy |
| 5 | chain_tangents6 | P,x(45) | D(126) | 21 | y, seis dy |
| 6 | chain_spatial | P(42) | V,F,I(48) | 56 | V_A(6),F_A(6),I_A(36),h_A(6),potencia,energía |
| 7 | chain_proximity | P(42) | x,a,b(9) | 80 | y(3),q(3),t,s, Jq(54),grad_s(18) |

R: `geo_catalogo_integracion()` devuelve IDs y tamaños; `geo_integracion(operacion,a,b=numeric())` llama sólo C23. Python: `GeoAlgSpa().integration_sizes(name)`, `.integration(name,a,b=())`. Matrices en orden por filas. No usar `source` de funciones R internas; paquete registrado. Errores R/Python no se convierten en resultados geométricos. No se aceptan extrapolaciones de capacidades por FFI.

Ejemplo R (después del ejecutable):

```r
p <- unlist(lapply(1:3, function(i) vmar.geoalgspa::geo_lie("se3_exp", c(0,0,0,diag(3)[,i]), c(i,i+1))))
x <- c(1,2,3)
y <- vmar.geoalgspa::geo_integracion("chain_apply",p,x)
J <- matrix(vmar.geoalgspa::geo_integracion("chain_jacobian",p,x),3,byrow=TRUE)
```

Para el ejemplo anterior las tres traslaciones valen 1 en ejes distintos y y=(2,3,4). Consulte el fixture E19 para las traslaciones (1,2,3) y referencia y=(2,4,6).

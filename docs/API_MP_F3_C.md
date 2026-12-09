# API MP-F3-C (0.4.0 candidato)

Encabezado `include/vmar_geoalgspa/spatial.h`. Diez funciones matemáticas `vmar_geo_spatial_*` y cuatro símbolos de transporte `vmar_geo_c_abi`, `vmar_geo_c_sizes`, `vmar_geo_c_eval`, `vmar_geo_c_bridge`. Se preservan A/B. Los nombres/firmas definitivos se leen del encabezado. ABI C=10000. FFI con IDs 1..10, matrices por filas, dimensiones en elementos, segunda entrada vacía si b=0.

| ID | Operación | a | b | salida |
|---:|---|---:|---:|---:|
|1|motion (pose, movimiento)|14|6|6|
|2|force (pose, fuerza)|14|6|6|
|3|cross_motion (V,W)|6|6|6|
|4|cross_force (V,F)|6|6|6|
|5|inertia (m,c,Ic)|13|0|36|
|6|inertia_check|36|0|1|
|7|inertia_reframe (pose,I)|14|36|36|
|8|momentum (I,V)|36|6|6|
|9|energy (I,V)|36|6|1|
|10|power (V,F)|6|6|1|

`inertia_check` devuelve 1 si la estructura supera la tolerancia; en otro caso, error explícito, sin modificar salida. No devuelve certificación exacta. Pose: R(9), p(3), destino, origen; inercia: m, c(3), Ic(9). R: `geo_espacial(operacion,a,b=numeric())`, `geo_catalogo_espacial()`. Python: `GeoAlgSpa.spatial(operation,a,b=())`. La entrada R matricial individual se aplana por filas; las estructuras concatenadas deben prepararse explícitamente.

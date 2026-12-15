# Aceptación local de GeoAlgSpa 1.2.0

## Integración

GeoAlgSpa 1.2.0 utiliza NumAlg 1.3.0, fijado al commit
`3f358526315363b17569ae3a00ba37a810f92695`.

La operación de Jacobianos de Lie H utiliza la exponencial matricial
NA-H mediante buffers proporcionados por el llamador.

## Resultados

- C23 Release y consumidor CMake instalados correctamente.
- CTest Release y ASan/UBSan aprobados en las baterías registradas.
- Jacobianos C directos 24/24.
- R CMD check Status: OK y comparación B/H 32/32.
- Python unittest 33/33 y comparación B/H 32/32.
- Símbolos públicos 118/118, con los 113 anteriores preservados.
- Contratos FFI A–F 125/125 y protocolo G ABI 10000.
- Oráculo decimal independiente 64/64.
- Rechazos angulares 8/8.

## Evidencias

Consultar `evidence/acceptance_1.2.0/resumen.json` y
`evidence/acceptance_1.2.0/comparacion_oraculo_decimal.csv`.

Los logs originales se conservan en el directorio externo de validación.
Sus huellas SHA-256 figuran en el resumen.

El oráculo se encuentra en `scripts/oraculo_lie_decimal.py`.
Para reproducirlo, utilizar el paquete Python 1.2.0 instalado,
definir VMAR_GEOALGSPA_LIB y pasar un directorio de salida existente.

## Alcance

La auditoría verificó símbolos, dimensiones FFI y preservación textual
de las cabeceras anteriores. La compatibilidad binaria depende también
de la plataforma, el compilador y las condiciones de enlace.

Los binarios examinados se construyeron para macOS 15.7, x86_64.
ASan se ejecutó con detección de fugas desactivada.

Esta aceptación es local. La publicación y las etiquetas de GitHub
se gestionarán en una etapa posterior.

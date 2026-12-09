# Fuentes y recuperación MP-RG-001

1. `Plan_Maestro_vMAR_MP-F0-E_EC_MP-F1-Final_NumAlg_1.2.0.docx`, 08/12/2026: pp. 4–7 (responsabilidades, 23 requisitos y secuencia), pp. 9–10 (CT01–CT14), pp. 19–22 (NumAlg 1.2.0 y continuidad). Se consultó la representación textual completa disponible en el proyecto.
2. `D04_matriz_rectora_25.csv`: C-001–C-023; recuperación puntual del ámbito de GeoAlgSpa. `D06_contratos.csv`: CT01–CT14 recuperados. El texto original completo SPEC-01 no fue localizado; el contrato por operación de A es candidato y esta limitación sigue abierta.
3. Prompt de continuidad del investigador de 08/12/2026, reglas MP-RG-001/002/003, bloques de MP-F3 acordados en la conversación.
4. Repositorio oficial: https://github.com/RubenMoreValencia/vMAR.NumAlg/tree/695af3e311f42e9b931d9541d01bc447bd61f5cf ; revisión recuperada mediante acceso GitHub. Se consultaron blobs de todos los archivos CMake, licencia, encabezados y fuentes de construcción enumerados en `NUMALG_SOURCE_LOCK.csv`. El ZIP local NumAlg se extrajo y los 26 blobs coincidieron. Se construyó esa fuente sin modificaciones, tanto Release como con sanitizadores. No se afirma equivalencia de todos los archivos auxiliares del repositorio ni una nueva certificación de MP-F2.
5. Contrato NA-AD-01: https://github.com/RubenMoreValencia/vMAR.NumAlg/blob/695af3e311f42e9b931d9541d01bc447bd61f5cf/docs/DIFERENCIAL_1_2.md ; API `include/vmar_numalg/differential.h`, `vector.h`, `matrix.h`, `status.h`, y workspace. La implementación usa esos contratos directamente.
6. `vMAR.GeoAlgSpa_MP-F3_0.1.0_Candidato_Funcional.zip`, entrega previa de la conversación. SHA-256 y manifiesto 44/44 en `evidence/base_candidate_manifest.log`. La copia local también coincide con los 44 archivos sellados. Se preservaron funciones/IDs históricos; se refactorizaron y ampliaron los núcleos geométricos según el bloque A, y se repitió su regresión.

NumPy/SciPy y `Fraction` son oráculos independientes de ejecución; no constituyen dependencias de la biblioteca. No se incorporó código de otros motores, no se publicó remotamente y no se atribuye a SPEC-01 un texto que no se recuperó.

## Recuperación específica D

ZIP real 0.4.0 con manifiesto verificado; `validar_R_MP_F3_C_HF1.R` recuperado del proyecto, validación local 0.4.0 comunicada por investigador. Word Plan Maestro leído de su XML original: CT04–06 (precisión, marcos y geometría), CT09–10 y síntesis D05 GeoAlgSpa, responsabilidad de NA-AD-01. Se inspeccionaron los documentos de Prototypes e Image indicados en el contrato D, sin copiar sus motores. No se consultó una nueva revisión remota para D: se usa el lock publicado recuperado previamente y se comprobó localmente 26/26.

## Recuperación específica E
ZIP real D 0.5.0 recuperado y verificado (277 entradas); SHA256 4df9e19898817801af968358fb40e8562dbc51049f887051c603617f30eeeef2. Plan Maestro DOCX leído directamente (tabla CT05/06/09/10 y continuidad MP-RG-001/002/003). No se recuperó SPEC-01 original. D recompilado sobre NumAlg 1.2.0 verificado para extraer ABI y dimensiones de los 116 contratos existentes y ejecutar un consumidor D con E en Linux. Los archivos históricos y los resultados D aportados por el investigador no se contabilizan como una ejecución E. No se modificaron las fuentes de NumAlg ni se publicó remotamente.

## Recuperación Final

Plan Maestro DOCX reabierto directamente, SHA-256 `b6d5df07495350b0753547778a4ff5ec8af98bbd086dadd102a5942cbb3013b8`. ZIP E SHA-256 `1bcc0ec742b9cd9330488727915733e9e322d3f03a461c9232894ad66f815e84`, 344 entradas verificadas. Fuente NumAlg 26/26 verificada de nuevo; no se modificó. Los archivos fuente de E (14) conservan huella idéntica. Se consultó el índice de repositorios GitHub del investigador para vMAR y se buscó SPEC-01 sin resultado literal; tampoco se encontró ese nombre en el ZIP vMAR_Proyecto. No se sustituye la fuente original ni se publica el documento maestro privado. Se usan la síntesis del documento y matrices de trazabilidad anteriores para la correspondencia reconstruida. Los registros macOS/R E de 08/12/2026 fueron aportados por el investigador y no se presentan como logs locales de Final.

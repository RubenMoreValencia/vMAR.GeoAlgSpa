# Continuidad Plan Maestro: MP-F3

## Fuentes recuperadas

1. Prompt de continuidad entregado en la conversación del 2026-12-08, título «CONTINUIDAD DEL PLAN MAESTRO DEL ECOSISTEMA vMAR».
2. ZIP original `vMAR.NumAlg.zip` del proyecto, **1.2.0**, con encabezados, fuente, CMake, documentos MP-F1 y evidencia NA-AD-01.
3. Repositorio oficial `https://github.com/RubenMoreValencia/vMAR.NumAlg`, rama `main`, README con versión 1.2.0 y CHANGELOG.
4. Repositorio `https://github.com/RubenMoreValencia/vMAR` como motor dinámico existente. El repositorio público `RubenMoreValencia/vMAR.GeoAlgSpa` no estaba disponible en esta consulta.
5. Matriz histórica `D04_matriz_rectora_25.csv` del proyecto: capacidades C-012 a C-018 para cuaterniones, SO/SE, Lie, adjuntos, marcos; en la matriz esos contratos estaban marcados pendientes.

## Resultado de la recuperación

NumAlg provee norma, dot, GEMM, GEMV, transposición y operaciones diferenciales (código C23). La geometría SO3/SE3 es una especialización nueva; no se debe incorporar dentro de NumAlg. GeoAlgSpa es consumidor independiente de NumAlg, sin dependencia de los motores neuronales ni de los sistemas observacionales ADTR/ML.

El proyecto de continuidad describe MP-F0 y MP-F1 aprobados; el documento rector de partida que se pudo recuperar a través de los documentos históricos conserva campos de contratos geométricos que aún no tienen valor formal explícito. **Se aplica la continuidad de fases sin reabrir desarrollos; la compatibilidad final de la convención espacial debe contrastarse cuando se tenga la fuente original literal**. Esta candidata no se publicará sin esa comprobación.

## Avance implementado, sin hitos artificiales

Se integra una primera biblioteca funcional: archivo de encabezado público, SO3, cuaterniones, SE3, adjuntos, FFI R/Python, pruebas C, oráculos SciPy, documentación y guías. La carpeta fuente es distribuible para CLion/CMake; NumAlg no se duplica. ABI 0.1.0 experimental, MIT y CITATION incluidos.

## Continuidad funcional sin reabrir NumAlg

Ampliación versionada posterior de la misma biblioteca: SO2 y SE2 → propiedades de diferenciación geométrica JVP y jacobianos → SLERP/interpolación → análisis de singularidades/condition → banco ampliado de invariantes. Validadas las dependencias mínimas, proceder a la futura `vMAR.CinEstArt` MP-F4; no anticipar Opt ni Signal sin prerrequisito real.

El README público de NumAlg 1.2.0 conserva una referencia anterior a pruebas R/macOS pendientes, aunque el prompt de continuidad registra controles posteriores; esto constituye una diferencia de actualización documental, no evidencia de incompatibilidad del núcleo.

No se realizó `git push`, no se inventaron revisiones remotas y no se altera el historial de repositorios del ecosistema.

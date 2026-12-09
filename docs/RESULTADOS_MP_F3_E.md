# Resultados efectivos — MP-F3-E 0.6.0

Linux x86_64: reproducción limpia mediante `scripts/validar_mpf3e.sh`, RUN_R=0; fuente D 277 entradas verificadas, lock NumAlg 26/26, 12 archivos anteriores de src idénticos. 10/10 CTest Release y 10/10 ASan/UBSan, 225 comprobaciones E por perfil y fixture compartido 7/7. Consumidor instalado 1/1, Python instalado 29/29. 107 símbolos públicos exportados, 98/98 anteriores, 116/116 ABI/tamaños previos. Se recompiló el D original, se extrajo snapshot FFI_D_LOCK.csv, se construyó el consumidor D y se ejecutó el mismo binario contra E por LD_LIBRARY_PATH en Linux (registro ABI_binary_D_to_E.log). No se declara equivalente para todos los ABI/plataformas.

Oráculos acumulativos, ejecutados en E: A 10420, B 4752, C 1540 (incluye cuatro rechazos), D 4528 + 5 rechazos, histórico 308; E 2306 + 4 rechazos. Total con la convención histórica: 23863 comparaciones/rechazos registrados. E19 7/7 C y Python, no se agrega al conteo E del oráculo. R preparado, no ejecutado aquí.

| Banco E | Comparaciones | Máximo absoluto |
|---|---:|---:|
| E15 producto y acción | 256 | 8.881784e-16 |
| E16 analítico/primal/AD | 640 | 7.105427e-15 |
| E16 diferencias finitas | 256 | 1.423757e-8 |
| E17 movimiento/fuerza/inercia/momento/potencia/energía | 768 | 1.132427e-14 |
| E18 proyección/Jq/gradiente | 384 | 8.881784e-15 |
| E20 identidad y segmento colapsado | 2 | 0 |

Cuatro rechazos esperados del oráculo E: marco incompatible, NaN, rotación inválida y kink. Las pruebas C incluyen capacidades n/k, overflow de composición y atomicidad. La referencia E16 directa no utiliza los adjuntos ni AD del motor; diferencias finitas también tienen error de aproximación propio. No comparar como si fueran misma fuente de error. Las referencias externas son herramientas de validación, no dependencias de ejecución.

Benchmark nativo en este entorno: véase benchmark_integration.csv. Cadena de 3 factores, composición 16.93 us, Jacobiano 47.73 us, 1 tangente 38.32 us, 16 tangentes 119.08 us (7.44 us/dirección); cadena 16 factores, composición 108.58 us, Jacobiano 230.38 us, 16 tangentes 356.55 us. Mide coste completo por llamada, no garantiza tiempo real. Reproducir en macOS; los valores son de una ejecución, no intervalos de confianza. R 0.6.0 y macOS pendientes. Se conserva la aceptación D comunicada por el investigador, no se confunde con ejecución E.

# Integración GeoAlgSpa 1.2.0 ↔ NumAlg 1.3.0

## Alcance y estado

La integración 1.2.0 se prepara sobre el árbol local GEO-H02 1.1.0 aportado por el investigador. El HEAD anterior era `7a99c0f1fbaf04f1bc6806d7574ed97e63cba8ef` y GEO-H02 estaba pendiente de commit. El proveedor se fija en `3f358526315363b17569ae3a00ba37a810f92695` mediante los blobs de `NUMALG_SOURCE_LOCK.csv`. La aceptación de esta integración sigue pendiente. Los resultados históricos de GEO-H02 corresponden a 1.1.0.

El Plan Maestro, §3, presenta A–F como un mapa de aprovechamiento y aclara que sus flechas no forman un nuevo grafo obligatorio de dependencias; §4 conserva enlaces candidatos sin autorizar su cambio automático a dependencias de compilación. La implementación propuesta sigue ese criterio: se integra NumAlg en GeoAlgSpa porque existe una operación geométrica concreta que consume el proveedor, y no se afirma que todas las capacidades NA-H se conviertan en dependencias de GeoAlgSpa.

La unidad de integración es `geo_lie_jacobian_h`, que calcula `J_l(x)=phi_1(ad_x)` o `J_r(x)=phi_1(-ad_x)` para SO(2), SO(3), SE(2) y SE(3).

## Relación matemática y contrato

Para `phi_1(A)=sum_{k≥0} A^k/(k+1)!`, se usa la identidad de bloques:

```text
exp([ A  I ]) = [ exp(A)  phi_1(A) ]
    ([ 0  0 ])   [    0        I    ]
```

Se construye una matriz de orden `2n`, con `A=ad_x` para el Jacobiano izquierdo y `A=-ad_x` para el derecho. El bloque superior derecho es el resultado. Las dimensiones de `ad_x` son 1, 3, 3 y 6. Se mantiene el dominio angular anterior `||omega|| ≤ 2π`; para SE(2)/SO(2) `omega=x[0]`, para SE(3)/SO(3) son las tres primeras coordenadas. El formato de matriz es row-major.

GeoAlgSpa consulta `vmar_nah_layout(VMAR_NAH_EXPM,2n,2n,...)`, entrega la entrada a `vmar_nah_run`, y proporciona a NumAlg buffers explícitos de salida temporal, workspace real e índices. No utiliza `vmar_nah_ffi_v1`, que reserva memoria internamente. La salida pública se copia solo después del éxito, por lo que un fallo no entrega una matriz parcial.

## Interfaces y compatibilidad

| Superficie | Cambio |
|---|---|
| C tipada | Se agregan `vmar_geo_lie_jacobian_h_workspace` y `vmar_geo_lie_jacobian_h`; el llamador aporta buffers. |
| C FFI | Se agrega protocolo G, ABI `10000`, con query y ejecución para `.C` y ctypes. El contrato está en `FFI_G_1_0_LOCK.csv`. |
| R | Se exporta `geo_lie_jacobian_h(grupo,x,right=FALSE)`, matriz en orden por filas. |
| Python | `GeoAlgSpa.lie_jacobian_h(group,x,right=False,iteration_budget=4096)` devuelve una tupla plana row-major. |
| Previas | B y sus IDs, resultados de `geo_lie_jacobian`, SOVERSION 0 y la compatibilidad ABI previa permanecen. |

## Lock y comprobación de consumidor

`NUMALG_SOURCE_LOCK.csv` registra 28 archivos fuente/headers usados por la compilación y los Git blob SHA-1 esperados para el commit fijo. `scripts/verificar_fuente_numalg.py` compara estos blobs, pero debe ejecutarse en la aceptación final. `CMakeLists.txt` comprueba símbolos NA-AD-01 y NA-H al configurar. El paquete instalado de GeoAlgSpa también rechaza un NumAlg sin `vmar_nah_layout/run`. Las versiones requeridas se declaran en DESCRIPTION y en el paquete candidato; los consumidores deben fijar GeoAlgSpa 1.2.0 exactamente cuando decidan migrar.

Este lock no reemplaza una etiqueta o un release de NumAlg. Tampoco obliga a consumidores existentes a cambiar su pin: cada consumidor conserva su combinación publicada hasta completar su propio análisis, aceptación y actualización de lock.

## Trazabilidad de aceptación

| Criterio | Evidencia de implementación | Estado |
|---|---|---|
| Proveedor inmutable | Commit y blobs de `NUMALG_SOURCE_LOCK.csv` | Preparado; falta ejecutar verificador en la aceptación final |
| Coordinación de API | NA-H `EXPM` invocado desde `src/lie.c`; gate CMake | Implementado en fuente; build pendiente |
| Contrato de memoria | Query más workspace aportado por el usuario | Implementado en fuente; ASan/UBSan pendiente |
| Compatibilidad | Ruta B conservada; G separado; SOVERSION 0 | Revisión de diff; cotejo binario/API pendiente |
| Wrappers | R exportado y Python ctypes ligados al puente G | Implementados en fuente; package checks pendientes |
| Matemática | Comparar B y G contra referencia independiente para cuatro grupos, left/right, cero y cercanías de límites angulares | Pendiente; no declarar PASS |
| Integración de instalación | Consumidor CMake con NumAlg 1.3.0 exacto y prueba de rechazo con proveedor incompatible | Pendiente |
| Publicación | Versión, CHANGELOG, locks y documentación preparados | No publicada |

## Secuencia para cerrar el candidato

1. Ejecutar el verificador de blobs contra el árbol NumAlg del commit fijado; compilar NumAlg e instalarlo en un prefijo aislado.
2. Configurar GeoAlgSpa Release y ASan/UBSan contra ese prefijo; compilar y ejecutar la aceptación completa existente más los nuevos casos G.
3. Contrastar `geo_lie_jacobian_h` con `geo_lie_jacobian` y un oráculo independiente: todos los grupos, left/right, vector cero, valores pequeños, varias direcciones de traslación SE(2)/SE(3), y ángulos dentro y fuera del dominio.
4. Instalar y consumir con `find_package(vmar_geoalgspa 1.2.0 EXACT CONFIG REQUIRED)`; comprobar la falla de configuración ante NumAlg sin NA-H.
5. Ejecutar R CMD check y suite Python con el mismo binario C23; revisar símbolos/API/ABI, actualizar `SHA256SUMS` y registrar logs/manifest de aceptación.
6. Solo tras el cierre, fijar el commit definitivo y actualizar cada consumidor que tenga justificación directa.

Los pasos anteriores son procedimiento pendiente, no resultados ya obtenidos. No se ejecutaron compilaciones ni pruebas como parte de este cambio.

## Coordinación horizontal del ecosistema

La auditoría de los ZIP adjuntos y de los manifiestos disponibles muestra una migración desigual y deliberadamente no transitiva:

| Biblioteca/consumidor | Relación observada en su snapshot | Acción de coordinación |
|---|---|---|
| NumAlg 1.3.0 | Proveedor de NA-H; commit fijado en este candidato | Mantener fuente y API como unidad proveedora |
| GeoAlgSpa 1.1.0 | Baseline existente con NumAlg 1.2.0 | Este candidato propone 1.2.0 y NA-H para Jacobianos de Lie |
| CinEstArt 1.2.0 | Lock del ZIP: NumAlg 1.2.0 `695af3e`; GeoAlgSpa 1.0.0 `1c6c574` | No alterar: migración solo si una operación de CinEstArt necesita el contrato nuevo |
| DinDifMBody 1.1.0 | Lock del ZIP: NumAlg 1.2.0 `695af3e`; GeoAlgSpa 1.0.0 `1c6c574`; CinEstArt 1.1.0 `4c07f0b` | Mantener combinación reproducible; evaluar una revisión propia luego de aceptación |
| CtrlMov 0.1.0 | Lock candidato fija NumAlg 1.3.0 `3f358526`; selecciona NA-H01–04, sin afirmar tag | Revalidar contra GeoAlgSpa 1.2.0 aceptada y fijar ambos commits juntos si utiliza este Jacobiano |
| Opt 0.1.0 | NumAlg 1.3.0 `3f358526`, candidato bajo revisión; requiere dot y norma infinito vectorial | Mantener contrato/lock individual; no introducir GeoAlgSpa por transitividad |
| Signal 0.1.0 | NumAlg 1.3.0 candidato, usa `vmar_na_dot`; lock reporta aceptación local del consumidor y no promoción del proveedor | Mantener pin de operación; no agregar GeoAlgSpa |
| EstObs 0.1.0 | NumAlg 1.3.0 candidato; Signal es opcional y no hay dependencia de GeoAlgSpa | Mantener pin de operación; no agregar GeoAlgSpa |
| IdentSys 0.1.0 | NumAlg 1.3.0 `3f358526`; compone Opt 0.1.0 `54ebbf9`, EstObs 0.1.0 `42706a6`, Signal 0.1.0 `56ef786` y otros pins propios | Revisar grafo al fijar commits aceptados; conservar el pin de proveedor explícito |
| PlanTray 0.1.5 | `compile_dependencies=none`; GeoAlgSpa aparece solo como candidato de composición | Mantener desacoplamiento; fijar GeoAlgSpa solo si su integración lo requiere |
| Contact 0.1.0 | NumAlg directo: ninguno; GeoAlgSpa opcional con nota histórica 1.1.0 sin release/tag; Opt no enlazado por CONTACT-H01 | No agregar dependencia de compilación ni repinar motores |
| Hybrid 0.1.0 | NumAlg 1.3.0 aparece como no dependencia directa; composición DinDifMBody sin pin local verificado | No agregar pin de GeoAlgSpa/NumAlg sin necesidad geométrica comprobada |
| ML, MLP, MLP.RL, Prototypes, Image, ADTR y vMAR | Responsabilidades y contratos especializados; no se observa necesidad directa de este operador | Conservar sus versiones y locks; coordinación por interfaz, no por actualización masiva |

Las filas describen los artefactos adjuntos, no certifican el estado de publicación de todas sus ramas remotas. Para la coordinación horizontal, una dependencia se actualiza cuando el consumidor la invoca y puede fijar el proveedor exacto; compartir el ecosistema no convierte una biblioteca en dependencia de todas las demás.


## Aceptación local 1.2.0

La validación posterior al candidato quedó registrada en
`docs/ACEPTACION_GEOALGSPA_1.2.0.md` y
`evidence/acceptance_1.2.0/resumen.json`.

La integración con NumAlg 1.3.0 superó las baterías C, R, Python,
sanitizadores y el oráculo decimal independiente.

Los consumidores existentes conservan sus propios locks hasta
validar una migración específica.

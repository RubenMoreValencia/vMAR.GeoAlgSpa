# Publicación con GitHub Desktop — vMAR.GeoAlgSpa 1.0.0

**Primero validar; publicar después.** Este ZIP contiene una carpeta de código fuente, no un repositorio remoto ni un historial Git inventado. No se incluye `.git`. Conservar historial si ya existe un repositorio. NumAlg se conserva como dependencia independiente, no dentro de esta carpeta.

## 1. Validación local

Descomprimir `vMAR.GeoAlgSpa_1.0.0.zip` en un directorio de trabajo, por ejemplo `~/Downloads/vMAR.GeoAlgSpa`. Desde la raíz, en Terminal:

```sh
shasum -a 256 -c SHA256SUMS
```

RStudio: Session → Restart R; ejecutar en Console, no en Terminal:

```r
setwd("~/Downloads/vMAR.GeoAlgSpa")
Sys.unsetenv(c("VMAR_GEO_WORK", "VMAR_GEOALGSPA_LIB", "VMAR_GEO_E_SOURCE"))
Sys.setenv(NUMALG_SOURCE=path.expand("~/Downloads/vMAR.NumAlg"),
           PYTHON=path.expand("~/.venvs/vmar-geo/bin/python"),
           MACOSX_DEPLOYMENT_TARGET="15.7")
source("reference/run_in_RStudio_MP_F3_Final.R")
```

El runner busca el directorio E sellado en Downloads para la prueba de compatibilidad binaria. Si está en otra ruta, establecer `VMAR_GEO_E_SOURCE` antes del source. Si no está disponible, deja un log explícito de replay no ejecutado; no afirma compatibilidad macOS. El proceso genera `Validacion_GeoAlgSpa_Final_FECHA_HORA` al lado de la carpeta raíz. No instala globalmente R ni altera fuentes. Criterios en ACTA_CIERRE_MP_F3.md. Si se produce error, conservar directorio y logs; no modificar manualmente el manifiesto ni relajar los gates.

## 2. Crear repositorio nuevo (si no existe)

En GitHub Desktop, iniciar sesión con la cuenta propietaria, seleccionar File → Add Local Repository y elegir la carpeta `vMAR.GeoAlgSpa` descomprimida. Si aún no es Git, usar el enlace para crear repositorio allí. Alternativa: File → New Repository, Name `vMAR.GeoAlgSpa`, Local path igual al directorio padre, verificando que no se cree una carpeta doble `vMAR.GeoAlgSpa/vMAR.GeoAlgSpa`. No seleccionar inicialización adicional de README, Gitignore o licencia: ya vienen preparados. La carpeta raíz contiene CMakeLists.txt, README.md, LICENSE y bindings.

Revisar Changes: incluir fuentes, documentos, evidencias reproducibles y SHA256SUMS; no añadir builds, dylib/so, entorno virtual, `.RData`, archivos de IDE ni datos privados. El `.gitignore` suministrado excluye los artefactos locales habituales. Si GitHub Desktop crea archivos de inicialización, revisar que no sobreescriba los suministrados.

Commit sugerido:

- Summary: `Release vMAR.GeoAlgSpa 1.0.0 — MP-F3-Final`
- Description: `Consolidate A–E; preserve 107 public symbols and 123 FFI contracts; add final boundary tests, reproducible benchmarks and MP-F4 preflight. NumAlg 1.2.0 remains unchanged.`

Tras ratificación, Publish repository, confirmar propietario y nombre, y elegir visibilidad deliberadamente. Si desea un repositorio público, desmarcar Keep this code private cuando aparezca esa opción. No cambiar la visibilidad sin decisión del propietario. Verificar el remoto desde Repository → View on GitHub.

## 3. Si ya existe un repositorio

No inicializar otro repositorio ni sustituir `.git`. Clonar/abrir el existente en GitHub Desktop, actualizar mediante Fetch/Pull, respaldar cambios locales y copiar el contenido de esta distribución a la raíz del clon (mantener `.git`). Revisar diferencias y eliminaciones deliberadamente; resolver conflictos antes de commit. El manifiesto comprueba los archivos distribuidos; si se agregan o editan documentos después de aceptación, regenerar el manifiesto en el commit de publicación y comprobarlo. No incluir datos privados ni archivos externos de validación sin revisión. Commit y Push origin en la rama acordada.

## 4. Release

Cuando se haya ratificado 1.0.0, en GitHub web → Releases → Draft a new release, crear tag `v1.0.0` sobre el commit aprobado. Título: `vMAR.GeoAlgSpa 1.0.0 — MP-F3-Final`. Usar CHANGELOG.md y el acta ratificada como base, indicando dependencia NumAlg 1.2.0 y plataforma validada. Puede adjuntar el ZIP sellado; no adjuntar archivos de usuario o logs privados sin revisión. Verificar tag y contenido publicado. El ZIP de esta entrega no crea el tag por sí mismo.

## 5. Próximo consumidor

MP-F4 podrá fijar la revisión aprobada 1.0.0 y consumir `vmar::vmar_geoalgspa`. No copiar el motor a CinEstArt. Mantener NumAlg 1.2.0 instalado y su revisión verificada. La prueba preparatoria `examples/installed_consumer/mpf4_preflight.c` ya se ejercitó en Linux; CinEstArt todavía no se implementa en este repositorio.

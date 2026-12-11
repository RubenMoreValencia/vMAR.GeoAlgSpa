# Ejecutar en una sesión RStudio nueva, después de NATIVE PASS desde CLion.
local({
  raiz <- normalizePath(getwd(),mustWork=TRUE)
  if (!file.exists(file.path(raiz,"scripts","validar_geo_h02_1_1_0.sh"))) stop("Use setwd() en la raíz vMAR.GeoAlgSpa 1.1.0.")
  if ("vmar.geoalgspa" %in% loadedNamespaces()) stop("Reinicie R antes de evaluar la candidata.")
  trabajo <- Sys.getenv("VMAR_GEO_WORK")
  if (!nzchar(trabajo)) stop("Defina VMAR_GEO_WORK con el mismo directorio usado en CLion.")
  trabajo <- normalizePath(trabajo,mustWork=TRUE)
  evidencia <- file.path(trabajo,"evidence")
  if (!file.exists(file.path(evidencia,"native_gates.ok"))) stop("Ejecute deps y native en CLion; se requiere NATIVE PASS.")
  motor <- trimws(readLines(file.path(evidencia,"library_path.txt"),warn=FALSE)[1L])
  if (!file.exists(motor)) stop("No se localiza el motor nativo registrado.")
  Sys.setenv(VMAR_GEOALGSPA_LIB=motor,VMAR_GEO_REQUIRE_NATIVE="1")
  r_check <- file.path(trabajo,"r-check")
  sufijo <- ""
  if (file.exists(file.path(r_check,"vmar.geoalgspa"))) {
    sufijo <- format(Sys.time(),"%Y%m%d_%H%M%S")
    r_check <- file.path(trabajo,paste0("r-check-",sufijo))
  }
  dir.create(r_check,recursive=TRUE,showWarnings=FALSE)
  nombre_log <- if (nzchar(sufijo)) paste0("R_CMD_check_RStudio_",sufijo,".log") else "R_CMD_check_RStudio.log"
  log <- file.path(evidencia,nombre_log)
  Rscript <- Sys.which("Rscript")
  if (!nzchar(Rscript)) stop("Rscript no está disponible en la instalación activa de R.")
  estado <- system2(Rscript,c(file.path(raiz,"scripts","validar_R_geo_h02.R"),raiz,r_check,motor),stdout=log,stderr=log)
  cat(readLines(log,warn=FALSE),sep="\n")
  if (estado!=0L || !file.exists(file.path(r_check,"r_gates.ok"))) stop("R GEO-H02 no pasó; revisar ",log)
  writeLines("PASS",file.path(evidencia,"r_gates.ok"))
  cat("GEO-H02 RSTUDIO PASS — evidencia: ",evidencia,"\n",sep="")
})

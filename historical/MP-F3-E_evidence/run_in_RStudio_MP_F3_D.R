# Ejecutar desde la raiz de la distribucion 0.5.0, en una sesion R nueva.
# No instala globalmente ni cambia las fuentes. Reutilizar resultados indicando
# VMAR_GEO_WORK a un directorio D ya construido (opcional).
local({
  raiz <- normalizePath(getwd(), mustWork=TRUE)
  stopifnot(file.exists(file.path(raiz,"scripts","validar_mpf3d.sh")))
  if ("vmar.geoalgspa" %in% loadedNamespaces()) stop("Reinicie la sesion R antes de ejecutar el candidato 0.5.0.")
  na <- Sys.getenv("NUMALG_SOURCE",path.expand("~/Downloads/vMAR.NumAlg"))
  py_default <- path.expand("~/.venvs/vmar-geo/bin/python")
  py <- Sys.getenv("PYTHON",if(file.exists(py_default))py_default else Sys.which("python3"))
  if (!dir.exists(na)||!nzchar(py)||!file.exists(py)) stop("Revise NUMALG_SOURCE y PYTHON.")
  trabajo <- Sys.getenv("VMAR_GEO_WORK")
  if (!nzchar(trabajo)) trabajo <- file.path(dirname(raiz),paste0("Validacion_GeoAlgSpa_D_",format(Sys.time(),"%Y%m%d_%H%M%S")))
  dir.create(trabajo,recursive=TRUE,showWarnings=FALSE);trabajo <- normalizePath(trabajo)
  Sys.setenv(NUMALG_SOURCE=na,PYTHON=py,VMAR_GEO_WORK=trabajo,RUN_R="1")
  if (Sys.info()[["sysname"]]=="Darwin") Sys.setenv(MACOSX_DEPLOYMENT_TARGET=Sys.getenv("MACOSX_DEPLOYMENT_TARGET","15.7"))
  ext <- if(Sys.info()[["sysname"]]=="Darwin") "dylib" else "so"
  motor <- file.path(trabajo,"geo-stage","lib",paste0("libvmar_geoalgspa.",ext))
  evidencia <- file.path(trabajo,"evidence")
  estado <- NA_integer_
  if (!file.exists(motor)) {
    estado <- system2("sh",shQuote(file.path(raiz,"scripts","validar_mpf3d.sh")))
    cat("Estado validacion integral:",estado,"\n")
  } else {
    sello <- file.path(evidencia,"candidate_version.txt")
    if(!file.exists(sello)||!identical(trimws(readLines(sello,warn=FALSE)),"0.5.0")) stop("Directorio de trabajo no pertenece a este candidato D.")
    cat("Reutilizando biblioteca D compilada; no se repiten las pruebas anteriores.\n")
  }
  if (!file.exists(motor)) stop("No se genero el motor. Revisar evidencias: ",evidencia)
  Sys.setenv(VMAR_GEOALGSPA_LIB=motor)
  # Paquete temporal compilado con adaptador registrado: source() de funciones
  # individuales ya no es una via soportada para la interfaz R 0.5.0.
  lib <- file.path(trabajo,"r-consumer-library");dir.create(lib,showWarnings=FALSE)
  fuente <- tempfile("geo-r-source-");dir.create(fuente)
  stopifnot(all(file.copy(list.files(file.path(raiz,"bindings","R"),all.files=TRUE,no..=TRUE,full.names=TRUE),fuente,recursive=TRUE)))
  Rbin <- file.path(R.home("bin"),"R")
  rc <- system2(Rbin,c("CMD","INSTALL",paste0("--library=",shQuote(lib)),shQuote(fuente)))
  if (rc!=0L) stop("Fallo R CMD INSTALL del adaptador registrado.")
  library(vmar.geoalgspa,lib.loc=lib)
  stopifnot(as.character(packageVersion("vmar.geoalgspa"))=="0.5.0")
  vmar.geoalgspa::geo_abrir(motor)
  # El oraculo C historico resuelve funciones del namespace y no de GlobalEnv.
  geo_espacial <- vmar.geoalgspa::geo_espacial
  source(file.path(raiz,"reference","oracle_spatial.R"),local=TRUE)
  tabla <- validar_espacial_R()
  dir.create(evidencia,recursive=TRUE,showWarnings=FALSE)
  write.csv(tabla,file.path(evidencia,"contraste_R_C23_MP_F3_C.csv"),row.names=FALSE)
  resumen <- aggregate(error ~ prueba,tabla,max)
  print(resumen,row.names=FALSE)
  cat("Regresion espacial R-C23:",sum(tabla$estado=="PASS"),"/",nrow(tabla),"\n")
  stopifnot(all(tabla$estado=="PASS"))
  source(file.path(raiz,"reference","oracle_geometry.R"),local=TRUE)
  tabla_d <- validar_geometria_R()
  write.csv(tabla_d,file.path(evidencia,"contraste_R_C23_MP_F3_D.csv"),row.names=FALSE)
  print(aggregate(error ~ prueba,tabla_d,max),row.names=FALSE)
  cat("Contrastes D R-C23:",sum(tabla_d$estado=="PASS"),"/",nrow(tabla_d),"\n")
  stopifnot(all(tabla_d$estado=="PASS"))
  log <- file.path(evidencia,"R_check.log")
  r_ok <- file.exists(log)&&any(grepl("R CMD check Status: OK",readLines(log,warn=FALSE),fixed=TRUE))
  cat("R CMD check:",if(r_ok) "OK" else "PENDIENTE / revisar R_check.log","\n")
  cat("Evidencias:",evidencia,"\n")
  stopifnot(all(tabla$estado=="PASS"))
  if (!r_ok || (!is.na(estado)&&estado!=0L) || !file.exists(file.path(evidencia,"native_gates.ok"))) stop("Oraculos R pasaron; validacion integral pendiente. Revisar evidencia.")
  writeLines("PASS",file.path(evidencia,"RStudio_D.ok"))
  cat("MP-F3-D RStudio: PASS\n")
})

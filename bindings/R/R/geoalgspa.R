.geo_dll <- new.env(parent = emptyenv())

#' Abrir el motor C23 de geometría
#'
#' Carga la biblioteca nativa compilada, no implementa geometría en R.
#' @param ruta Ruta a libvmar_geoalgspa.so o su equivalente macOS .dylib.
#' @return Objeto de conexión a una DLL nativa.
#' @useDynLib vmar.geoalgspa, .registration = TRUE, .fixes = "C_"
#' @export
geo_abrir <- function(ruta = Sys.getenv("VMAR_GEOALGSPA_LIB")) {
  if (!nzchar(ruta)) stop("Indique la ruta de la biblioteca nativa mediante VMAR_GEOALGSPA_LIB.")
  if (!file.exists(ruta)) stop("No existe el archivo nativo: ", ruta)
  ruta <- normalizePath(ruta, mustWork = TRUE)
  if (!is.null(.geo_dll$info)) {
    if (!identical(.geo_dll$ruta, ruta)) stop("Reinicie R antes de cambiar el motor nativo.")
    return(invisible(.geo_dll$info))
  }
  dll <- dyn.load(ruta)
  nombres <- c("vmar_geo_bridge", "vmar_geo_a_bridge", "vmar_geo_b_bridge", "vmar_geo_c_bridge",
               "vmar_geo_a_abi", "vmar_geo_b_abi", "vmar_geo_c_abi")
  simbolos <- lapply(nombres, function(n) getNativeSymbolInfo(n, PACKAGE = dll)$address)
  .Call(C_geo_bind, simbolos[[1L]], simbolos[[2L]], simbolos[[3L]], simbolos[[4L]],
        simbolos[[5L]], simbolos[[6L]], simbolos[[7L]])
  d <- lapply(c("vmar_geo_d_bridge", "vmar_geo_d_abi"),
              function(n) getNativeSymbolInfo(n, PACKAGE = dll)$address)
  .Call(C_geo_bind_d, d[[1L]], d[[2L]])
  e <- lapply(c("vmar_geo_e_bridge", "vmar_geo_e_abi"),
              function(n) getNativeSymbolInfo(n, PACKAGE = dll)$address)
  .Call(C_geo_bind_e, e[[1L]], e[[2L]])
  f <- lapply(c("vmar_geo_f_bridge", "vmar_geo_f_abi"),
              function(n) getNativeSymbolInfo(n, PACKAGE = dll)$address)
  .Call(C_geo_bind_f, f[[1L]], f[[2L]])
  h <- lapply(c("vmar_geo_lie_jacobian_h_workspace_bridge",
                "vmar_geo_lie_jacobian_h_bridge", "vmar_geo_h_abi"),
              function(n) getNativeSymbolInfo(n, PACKAGE = dll)$address)
  .Call(C_geo_bind_h, h[[1L]], h[[2L]], h[[3L]])
  .geo_dll$info <- dll
  .geo_dll$ruta <- ruta
  invisible(dll)
}

.geo_lista <- function() { if (is.null(.geo_dll$info)) geo_abrir(); invisible(NULL) }

.geo_c23 <- function(op, a, b = numeric(), marcos = c(1L, 1L, 1L, 1L), n = 12L) {
  dimensiones <- list(c(4L,0L), c(4L,4L), c(3L,0L), c(9L,0L),
                     c(12L,12L),c(12L,0L),c(12L,3L),c(6L,0L),
                     c(12L,0L),c(12L,0L),c(4L,0L),c(9L,0L))
  if (length(op)!=1L || is.na(op) || op<1L || op>12L ||
      !identical(as.integer(c(length(a),length(b))), dimensiones[[op]]))
    stop("Dimensiones incompatibles con el contrato de la operaci\u00f3n C23.")
  if (length(marcos) != 4L || anyNA(marcos) || any(marcos <= 0L)) stop("Marcos de referencia no v\u00e1lidos.")
  a <- c(as.double(a), rep(0, 12L - length(a)))
  b <- c(as.double(b), rep(0, 12L - length(b)))
   .geo_lista()
  salida <- .C(C_geo_legacy, op = as.integer(op), a = a, b = b,
               out = double(36), frames = as.integer(marcos),
               status = integer(1), NAOK = TRUE)
  if (salida$status != 0L) stop("Estado C23 vMAR.GeoAlgSpa: ", salida$status)
  list(valores = salida$out[seq_len(n)], marcos = salida$frames)
}

#' Exponencial del álgebra so(3)
#' @param omega Rotación vectorial en radianes (tres valores).
#' @return Matriz 3x3 (sin redondeo de presentación).
#' @export
geo_so3_exp <- function(omega) matrix(.geo_c23(3L, omega, n=9L)$valores, 3L, byrow=TRUE)

#' Logaritmo de SO(3)
#' @param r Matriz de rotación 3x3.
#' @return Vector de rotación en radianes.
#' @export
geo_so3_log <- function(r) .geo_c23(4L, as.double(t(r)), n=3L)$valores

#' Exponencial de se(3)
#' @param xi Twist [w,v] en orden angular, lineal; en SI y radianes.
#' @param marco_destino Identificador entero positivo del marco destino.
#' @param marco_origen Identificador entero positivo del marco origen.
#' @return Lista con matriz de rotación, traslación e identificadores de marcos.
#' @export
geo_se3_exp <- function(xi, marco_destino, marco_origen) {
  z <- .geo_c23(8L, xi, marcos=c(marco_destino,marco_origen,1L,1L))
  list(R=matrix(z$valores[1:9],3L,byrow=TRUE),t=z$valores[10:12],
       destino=z$marcos[1],origen=z$marcos[2])
}

.geo_aplanar <- function(p) {
  if (!is.list(p) || !identical(dim(p$R),c(3L,3L)) || length(p$t)!=3L)
    stop("Se requiere pose con R 3x3 y t de longitud tres.")
  c(as.double(t(p$R)),as.double(p$t))
}
.geo_marcos <- function(p) as.integer(c(p$destino,p$origen,1L,1L))
.geo_pose <- function(v, marcos) list(R=matrix(v[1:9],3L,byrow=TRUE),
                                     t=v[10:12],destino=marcos[1],origen=marcos[2])

#' Logaritmo de SE(3)
#' @param pose Estructura generada por geo_se3_exp.
#' @return Twist [w,v] de longitud seis.
#' @export
geo_se3_log <- function(pose) .geo_c23(9L,.geo_aplanar(pose),marcos=.geo_marcos(pose),n=6L)$valores

#' Componer dos poses compatibles T_AB y T_BC
#' @param a Transformación T_AB.
#' @param b Transformación T_BC.
#' @return Transformación T_AC.
#' @export
geo_se3_componer <- function(a,b) {
  z <- .geo_c23(5L,.geo_aplanar(a),.geo_aplanar(b),
                marcos=c(a$destino,a$origen,b$destino,b$origen))
  .geo_pose(z$valores,z$marcos)
}

#' Invertir una transformación rígida
#' @param pose Transformación T_AB.
#' @return Transformación T_BA.
#' @export
geo_se3_invertir <- function(pose) {
  z <- .geo_c23(6L,.geo_aplanar(pose),marcos=.geo_marcos(pose))
  .geo_pose(z$valores,z$marcos)
}

#' Aplicar una pose a un punto
#' @param pose Transformación T_AB.
#' @param punto Coordenadas del punto en el marco B.
#' @return Coordenadas en marco A.
#' @export
geo_se3_aplicar <- function(pose,punto) {
  .geo_c23(7L,.geo_aplanar(pose),punto,marcos=.geo_marcos(pose),n=3L)$valores
}

#' Matriz adjunta de una pose SE(3)
#' @param pose Pose con marcos explícitos.
#' @return Matriz 6x6 para twists ordenados [w,v].
#' @export
geo_se3_adjunto <- function(pose) {
  matrix(.geo_c23(10L,.geo_aplanar(pose),marcos=.geo_marcos(pose),n=36L)$valores,6L,byrow=TRUE)
}

#' Normalizar un cuaternión
#' @param q Cuaternión en orden [w,x,y,z].
#' @return Cuaternión unitario canonizado.
#' @export
geo_cuaternion_normalizar <- function(q) .geo_c23(1L,q,n=4L)$valores

#' Multiplicar dos cuaterniones
#' @param a Cuaternión izquierdo [w,x,y,z].
#' @param b Cuaternión derecho [w,x,y,z].
#' @return Producto unitario.
#' @export
geo_cuaternion_producto <- function(a,b) .geo_c23(2L,a,b,n=4L)$valores

#' Convertir cuaternión a matriz SO(3)
#' @param q Cuaternión [w,x,y,z].
#' @return Matriz 3x3.
#' @export
geo_cuaternion_a_so3 <- function(q) {
  matrix(.geo_c23(11L,q,n=9L)$valores,3L,byrow=TRUE)
}

#' Convertir matriz SO(3) a cuaternión
#' @param r Matriz 3x3.
#' @return Cuaternión [w,x,y,z].
#' @export
geo_so3_a_cuaternion <- function(r) .geo_c23(12L,as.double(t(r)),n=4L)$valores

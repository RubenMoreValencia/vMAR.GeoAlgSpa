.geo_catalogo_e <- matrix(c(42,0,14,42,3,3,42,3,54,45,63,12,45,126,21,42,48,56,42,9,80),ncol=3,byrow=TRUE,dimnames=list(c("chain_compose","chain_apply","chain_jacobian","chain_tangents3","chain_tangents6","chain_spatial","chain_proximity"),c("a","b","salida")))
#' Integración operacional nativa MP-F3-E
#' @param operacion Nombre del catálogo de integración.
#' @param a Entrada principal, vector o matriz en orden por filas.
#' @param b Segunda entrada numérica.
#' @return Vector numérico; el catálogo devuelve un data.frame.
#' @details Tres poses SE(3) de catorce valores cada una, en orden de composición.
#' Las tangentes son filas de 21 valores, tres twists derechos y dp.
#' Véase docs/API_MP_F3_E.md en la distribución C23.
#' @examples
#' \dontrun{
#' geo_abrir()
#' geo_integracion("chain_apply", rep(geo_lie("se3_identity",1),3), c(1,2,3))
#' }
#' @rdname geo_integracion
#' @export
geo_integracion <- function(operacion,a,b=numeric()) {
  op <- match(operacion,rownames(.geo_catalogo_e))
  if(length(op)!=1L||is.na(op)) stop("Operacion de integracion desconocida.")
  d <- .geo_catalogo_e[op,];a <- .geo_plano(a);b <- .geo_plano(b)
  if(length(a)!=d[1L]||length(b)!=d[2L]) stop("Dimensiones incompatibles con el contrato C23.")
  .geo_lista()
  z <- .C(C_geo_e,op=as.integer(op),a=a,ac=as.integer(length(a)),b=if(length(b)) b else double(1L),bc=as.integer(length(b)),out=double(d[3L]),oc=as.integer(d[3L]),status=integer(1L),NAOK=TRUE)
  if(z$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ",z$status)
  z$out
}
#' @rdname geo_integracion
#' @export
geo_catalogo_integracion <- function(){data.frame(operacion=rownames(.geo_catalogo_e),id=seq_len(nrow(.geo_catalogo_e)),a=.geo_catalogo_e[,1L],b=.geo_catalogo_e[,2L],salida=.geo_catalogo_e[,3L],row.names=NULL)}

.geo_catalogo_f <- matrix(c(14,14,6,6,1,36),ncol=3L,byrow=TRUE,
  dimnames=list(c("se3_pose_error","se3_log_differential"),c("a","b","salida")))

#' Operadores geométricos para control de tarea GEO-H02
#'
#' El error de pose es \eqn{\log(T_{\mathrm{ref}}^{-1}T_{\mathrm{actual}})}, expresado en el marco
#' origen de referencia. El diferencial del log devuelve \eqn{J_l(\xi)^{-1}} o \eqn{J_r(\xi)^{-1}}.
#' La carta principal admite norma angular menor que pi; el corte pi se rechaza
#' para el diferencial.
#' @param operacion Operación del catálogo GEO-H02.
#' @param a Entrada plana numérica.
#' @param b Segunda entrada plana, incluye la selección izquierda/derecha para dlog.
#' @return Vector numérico; el diferencial devuelve 36 valores por filas.
#' @examples
#' \dontrun{geo_abrir(); geo_se3_log_diferencial(c(.1,0,0,0,0,0), "derecha")}
#' @export
geo_tarea <- function(operacion,a,b=numeric()) {
  op <- match(operacion,rownames(.geo_catalogo_f))
  if(length(op)!=1L||is.na(op)) stop("Operacion GEO-H02 desconocida.")
  d <- .geo_catalogo_f[op,];a <- .geo_plano(a);b <- .geo_plano(b)
  if(length(a)!=d[1L]||length(b)!=d[2L]) stop("Dimensiones incompatibles con el contrato GEO-H02.")
  .geo_lista()
  z <- .C(C_geo_f,op=as.integer(op),a=a,ac=as.integer(length(a)),b=b,bc=as.integer(length(b)),
          out=double(d[3L]),oc=as.integer(d[3L]),status=integer(1L),NAOK=TRUE)
  if(z$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ",z$status)
  z$out
}

.geo_pose_f <- function(p) c(.geo_aplanar(p),as.double(p$destino),as.double(p$origen))

#' Error de pose SE(3) para control de tarea
#' @rdname geo_tarea
#' @param referencia Pose objetivo con marcos destino/origen explícitos.
#' @param actual Pose observada con los mismos marcos.
#' @return Twist de orden [omega,v] definido por \eqn{\xi=\log(T_{\mathrm{ref}}^{-1}T_{\mathrm{actual}})}.
#' @export
geo_se3_error_pose <- function(referencia,actual)
  geo_tarea("se3_pose_error",.geo_pose_f(referencia),.geo_pose_f(actual))

#' Diferencial izquierdo/derecho del logaritmo SE(3)
#' @rdname geo_tarea
#' @param xi Twist principal [omega,v].
#' @param lado "izquierda" o "derecha".
#' @return Matriz 6x6 que transforma la perturbación trivializada a d(log).
#' @export
geo_se3_log_diferencial <- function(xi,lado=c("izquierda","derecha")) {
  lado <- match.arg(lado)
  matrix(geo_tarea("se3_log_differential",xi,as.double(lado=="derecha")),6L,byrow=TRUE)
}

#' @rdname geo_tarea
#' @export
geo_catalogo_tarea <- function() data.frame(operacion=rownames(.geo_catalogo_f),id=seq_len(nrow(.geo_catalogo_f)),
  a=.geo_catalogo_f[,1L],b=.geo_catalogo_f[,2L],salida=.geo_catalogo_f[,3L],row.names=NULL)

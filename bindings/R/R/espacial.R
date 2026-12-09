.geo_catalogo_c <- matrix(c(14,6,6,14,6,6,6,6,6,6,6,6,13,0,36,36,0,1,14,36,36,36,6,6,36,6,1,6,6,1),ncol=3,byrow=TRUE,dimnames=list(c("motion","force","cross_motion","cross_force","inertia","inertia_check","inertia_reframe","momentum","energy","power"),c("a","b","salida")))
#' Álgebra espacial nativa MP-F3-C
#' @param operacion Nombre del catálogo espacial.
#' @param a Entrada principal, vector o matriz en orden por filas.
#' @param b Segunda entrada numérica.
#' @return Vector numérico; el catálogo devuelve un data.frame.
#' @details Orden angular primero. Las poses se expresan como en geo_lie.
#' La construcción de inercia recibe masa, centro de masa y tensor central por filas.
#' @examples
#' \dontrun{
#' geo_abrir()
#' geo_espacial("power", rep(1,6), rep(2,6))
#' }
#' @rdname geo_espacial
#' @export
geo_espacial <- function(operacion,a,b=numeric()) {
  op <- match(operacion,rownames(.geo_catalogo_c))
  if(length(op)!=1L||is.na(op)) stop("Operacion espacial desconocida.")
  d <- .geo_catalogo_c[op,];a <- .geo_plano(a);b <- .geo_plano(b)
  if(length(a)!=d[1L]||length(b)!=d[2L]) stop("Dimensiones incompatibles con el contrato C23.")
  .geo_lista()
  z <- .C(C_geo_c,op=as.integer(op),a=a,ac=as.integer(length(a)),b=if(length(b)) b else double(1L),bc=as.integer(length(b)),out=double(d[3L]),oc=as.integer(d[3L]),status=integer(1L),NAOK=TRUE)
  if(z$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ",z$status)
  z$out
}
#' @rdname geo_espacial
#' @export
geo_catalogo_espacial <- function(){data.frame(operacion=rownames(.geo_catalogo_c),id=seq_len(nrow(.geo_catalogo_c)),a=.geo_catalogo_c[,1L],b=.geo_catalogo_c[,2L],salida=.geo_catalogo_c[,3L],row.names=NULL)}

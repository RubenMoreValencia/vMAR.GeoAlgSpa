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

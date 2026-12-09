.geo_catalogo_d <- matrix(c(2,4,4,3,6,5,2,4,4,3,6,5,2,4,4,3,6,5,4,4,6,6,6,8,4,4,5,6,6,4,6,6,7,2,3,2,9,10,9,6,7,6,14,15,14,2,4,4,3,6,9,2,4,4,3,6,9,2,4,4,3,6,9,18,0,18,18,27,12,18,54,21,4,4,6,6,6,8,2,2,2,3,3,2,4,5,4),ncol=3,byrow=TRUE,dimnames=list(c("project_line2","project_line3","project_segment2","project_segment3","project_plane2","project_plane3","lines2","lines3","segments2","line_plane3","planes3","interp_so2","interp_so3","interp_se2","interp_se3","jac_line2","jac_line3","jac_segment2","jac_segment3","jac_plane2","jac_plane3","point_jacobian","point_tangents3","point_tangents6","segment_pair2","segment_pair3","line_condition2","line_condition3","interp_quat"),c("a","b","salida")))
#' Geometría computacional y diferencial nativa MP-F3-D
#' @param operacion Nombre del catálogo geométrico.
#' @param a Entrada principal, vector o matriz en orden por filas.
#' @param b Segunda entrada numérica.
#' @return Vector numérico; el catálogo devuelve un data.frame.
#' @details Las matrices se pasan por filas. Las proyecciones devuelven punto,
#' parámetro y distancia; las intersecciones devuelven una clase geométrica.
#' Las poses SE(3) se expresan como en geo_lie; las tangentes son filas de nueve valores.
#' Véase docs/API_MP_F3_D.md en la distribución C23.
#' @examples
#' \dontrun{
#' geo_abrir()
#' geo_geometria("project_line2", c(1,2), c(0,0,1,0))
#' }
#' @rdname geo_geometria
#' @export
geo_geometria <- function(operacion,a,b=numeric()) {
  op <- match(operacion,rownames(.geo_catalogo_d))
  if(length(op)!=1L||is.na(op)) stop("Operacion geometrica desconocida.")
  d <- .geo_catalogo_d[op,];a <- .geo_plano(a);b <- .geo_plano(b)
  if(length(a)!=d[1L]||length(b)!=d[2L]) stop("Dimensiones incompatibles con el contrato C23.")
  .geo_lista()
  z <- .C(C_geo_d,op=as.integer(op),a=a,ac=as.integer(length(a)),b=if(length(b)) b else double(1L),bc=as.integer(length(b)),out=double(d[3L]),oc=as.integer(d[3L]),status=integer(1L),NAOK=TRUE)
  if(z$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ",z$status)
  z$out
}
#' @rdname geo_geometria
#' @export
geo_catalogo_geometria <- function(){data.frame(operacion=rownames(.geo_catalogo_d),id=seq_len(nrow(.geo_catalogo_d)),a=.geo_catalogo_d[,1L],b=.geo_catalogo_d[,2L],salida=.geo_catalogo_d[,3L],row.names=NULL)}

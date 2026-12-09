# Catálogo de dimensiones de la interfaz B; el motor C23 valida capacidades.
.geo_catalogo_b <- matrix(c(
  1,0,4,
  4,0,1,
  3,0,9,
  9,0,3,
  3,0,9,
  9,0,3,
  6,0,16,
  16,0,6,
  1,0,2,
  2,0,1,
  3,0,9,
  9,0,3,
  3,2,6,
  6,0,3,
  1,0,6,
  6,6,6,
  6,0,6,
  6,2,2,
  6,0,9,
  6,2,14,
  14,0,6,
  1,0,14,
  14,14,14,
  14,0,14,
  14,3,3,
  14,0,36,
  2,0,1,
  9,0,9,
  1,0,1,
  3,0,9,
  3,0,9,
  6,0,36,
  1,0,1,
  1,0,1,
  3,0,9,
  3,0,9,
  3,0,9,
  3,0,9,
  6,0,36,
  6,0,36), ncol=3L, byrow=TRUE,
  dimnames=list(c("so2_hat",
    "so2_vee",
    "so3_hat",
    "so3_vee",
    "se2_hat",
    "se2_vee",
    "se3_hat",
    "se3_vee",
    "so2_exp",
    "so2_log",
    "so3_exp",
    "so3_log",
    "se2_exp",
    "se2_log",
    "se2_identity",
    "se2_compose",
    "se2_inverse",
    "se2_apply",
    "se2_adjoint",
    "se3_exp",
    "se3_log",
    "se3_identity",
    "se3_compose",
    "se3_inverse",
    "se3_apply",
    "se3_adjoint",
    "so2_adjoint",
    "so3_adjoint",
    "so2_ad",
    "so3_ad",
    "se2_ad",
    "se3_ad",
    "so2_jl",
    "so2_jr",
    "so3_jl",
    "so3_jr",
    "se2_jl",
    "se2_jr",
    "se3_jl",
    "se3_jr"), c("a","b","salida")))

#' Operaciones de grupos geométricos y álgebras de Lie MP-F3-B
#'
#' Consume la biblioteca nativa C23, sin algoritmos sustitutivos. Matrices en
#' orden por filas; ángulos en radianes; twists con parte angular primero.
#' Poses SE2: c,s,px,py,destino,origen. Poses SE3: R por filas, p, destino, origen.
#' @param operacion Nombre exacto del catálogo B.
#' @param a Entrada numérica principal.
#' @param b Segunda entrada numérica, vacía cuando no corresponde.
#' @return Vector numérico nativo o data.frame del catálogo, respectivamente.
#' @examples
#' \dontrun{
#' geo_abrir()
#' geo_lie("se2_exp", c(0.3,1,2), c(1,2))
#' geo_lie("se3_jl", c(0.2,0,0,1,2,3))
#' }
#' @rdname geo_lie
#' @export
geo_lie <- function(operacion, a, b=numeric()) {
  if (!is.character(operacion) || length(operacion)!=1L || is.na(operacion))
    stop("Indique un nombre de operaci\u00f3n.")
  op <- match(operacion, rownames(.geo_catalogo_b))
  if (is.na(op)) stop("Operaci\u00f3n Lie desconocida: ", operacion)
  dims <- .geo_catalogo_b[op,]
  a <- .geo_plano(a); b <- .geo_plano(b)
  if (length(a)!=dims[1L] || length(b)!=dims[2L])
    stop("Dimensiones incompatibles con el contrato C23.")
  .geo_lista()
  z <- .C(C_geo_b, op=as.integer(op),
    a=a, ac=as.integer(length(a)), b=if(length(b)) b else double(1L),
    bc=as.integer(length(b)), out=double(dims[3L]), oc=as.integer(dims[3L]),
    status=integer(1L), NAOK=TRUE)
  if (z$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ", z$status)
  z$out
}

#' @rdname geo_lie
#' @export
geo_catalogo_lie <- function() {
  data.frame(operacion=rownames(.geo_catalogo_b), id=seq_len(nrow(.geo_catalogo_b)),
    a=.geo_catalogo_b[,1L], b=.geo_catalogo_b[,2L], salida=.geo_catalogo_b[,3L], row.names=NULL)
}

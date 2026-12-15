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

#' Jacobiano de Lie calculado con la exponencial matricial de NumAlg 1.3.0
#'
#' Esta ruta aditiva calcula \code{phi1(+-ad(x))} mediante la exponencial de
#' una matriz por bloques. Usa el mismo motor C23 que las demás operaciones.
#' @param grupo Uno de \code{"so2"}, \code{"so3"}, \code{"se2"} o \code{"se3"}.
#' @param x Coordenadas del álgebra: 1, 3, 3 o 6 valores, respectivamente.
#' @param right Si es \code{TRUE}, calcula el Jacobiano derecho; de otro modo,
#'   calcula el izquierdo.
#' @return Matriz cuadrada en orden por filas, devuelta como matriz R.
#' @export
geo_lie_jacobian_h <- function(grupo, x, right=FALSE) {
  grupos <- c(so2=1L, so3=2L, se2=3L, se3=4L)
  if (length(grupo)!=1L || is.na(grupo) || !grupo %in% names(grupos))
    stop("Grupo Lie desconocido.")
  if (!is.logical(right) || length(right)!=1L || is.na(right))
    stop("right debe ser un valor l\u00f3gico \u00fanico.")
  g <- unname(grupos[[grupo]])
  x <- .geo_plano(x)
  dims <- c(1L,3L,3L,6L); n <- dims[g]
  if (length(x)!=n) stop("Dimensiones incompatibles con el grupo Lie.")
  .geo_lista()
  q <- .C(C_geo_h_sizes, group=as.integer(g), matrix_doubles=integer(1L),
          workspace_doubles=integer(1L), status=integer(1L))
  if (q$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ", q$status)
  z <- .C(C_geo_h, group=as.integer(g), x=x, xc=as.integer(n),
          right=as.integer(isTRUE(right)), out=double(q$matrix_doubles),
          oc=as.integer(q$matrix_doubles), workspace=double(q$workspace_doubles),
          workspace_capacity=as.integer(q$workspace_doubles), budget=4096L,
          status=integer(1L), NAOK=TRUE)
  if (z$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ", z$status)
  matrix(z$out,n,n,byrow=TRUE)
}

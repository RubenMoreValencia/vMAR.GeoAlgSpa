# Logical interface shapes, not mathematical algorithms. IDs must agree with
# the public C23 enum vmar_geo_a_operation. Native code checks every length.
.geo_catalogo_a <- matrix(c(
  2,0,2, 3,0,3, 2,2,1, 2,2,1, 3,3,3, 3,3,1, 2,2,2, 3,3,3,
  3,0,9, 9,0,3, 2,2,4, 3,3,9, 4,2,4, 9,9,9, 1,0,2, 2,0,1,
  2,2,2, 2,0,2, 2,2,2, 2,0,4, 4,0,2, 4,4,4, 4,0,4, 4,0,4,
  3,1,4, 4,0,4, 4,3,3, 9,9,9, 9,0,9, 9,3,3, 9,0,3,
  4,0,4, 4,4,4, 4,0,9, 9,0,4, 2,1,1, 9,1,1), ncol=3L, byrow=TRUE,
  dimnames=list(c("unit2", "unit3", "wedge2", "angle2", "cross3", "angle3",
    "project2", "project3", "skew3", "unskew3", "outer2", "outer3", "reframe2",
    "reframe3", "so2_from_angle", "so2_to_angle", "so2_compose", "so2_inverse",
    "so2_apply", "so2_to_matrix", "so2_from_matrix", "hamilton", "quat_conjugate",
    "quat_inverse", "quat_from_axis_angle", "quat_to_axis_angle", "quat_apply",
    "so3_compose", "so3_inverse", "so3_apply", "so3_diagnostics", "quat_normalize",
    "quat_compose", "quat_to_so3", "so3_to_quat", "so2_check", "so3_check"),
    c("a", "b", "salida")))

.geo_plano <- function(x) {
  if (!is.numeric(x)) stop("Las entradas deben ser num\u00e9ricas.")
  if (is.matrix(x)) as.double(t(x)) else as.double(x)
}

#' Operaciones de fundamentos geométricos MP-F3-A
#'
#' Ejecuta el motor científico nativo C23. Las matrices de entrada se convierten
#' a orden por filas; los resultados se devuelven como vectores en dicho orden.
#' Las rotaciones son activas y de mano derecha; los ángulos, en radianes;
#' los cuaterniones utilizan el orden w, x, y, z. No hay algoritmo sustituto en R.
#' @param operacion Nombre exacto del catálogo de geo_catalogo_fundamentos().
#' @param a Entrada numérica principal.
#' @param b Segunda entrada numérica, vacía si no corresponde.
#' @return geo_fundamentos devuelve un vector numérico; geo_catalogo_fundamentos
#' devuelve un data.frame con nombres, identificadores y dimensiones lógicas.
#' @examples
#' \dontrun{
#' geo_abrir()
#' geo_fundamentos("cross3", c(1,0,0), c(0,1,0))
#' geo_fundamentos("hamilton", c(0,1,0,0), c(0,0,1,0))
#' }
#' @rdname geo_fundamentos
#' @export
geo_fundamentos <- function(operacion, a, b=numeric()) {
  if (length(operacion)!=1L || is.na(operacion) || !is.character(operacion))
    stop("Indique un nombre de operaci\u00f3n.")
  op <- match(operacion, rownames(.geo_catalogo_a))
  if (is.na(op)) stop("Operaci\u00f3n de fundamentos desconocida: ", operacion)
  dims <- .geo_catalogo_a[op,]
  a <- .geo_plano(a); b <- .geo_plano(b)
  if (length(a)!=dims[1L] || length(b)!=dims[2L])
    stop("Dimensiones incompatibles con el contrato C23.")
  .geo_lista()
  z <- .C(C_geo_a,
    op=as.integer(op), a=a, ac=as.integer(length(a)),
    b=if (length(b)) b else double(1L), bc=as.integer(length(b)),
    out=double(dims[3L]), oc=as.integer(dims[3L]), status=integer(1L), NAOK=TRUE)
  if (z$status!=0L) stop("Estado C23 vMAR.GeoAlgSpa: ", z$status)
  z$out
}

#' @rdname geo_fundamentos
#' @export
geo_catalogo_fundamentos <- function() {
  data.frame(operacion=rownames(.geo_catalogo_a),
    id=seq_len(nrow(.geo_catalogo_a)), a=.geo_catalogo_a[,1L],
    b=.geo_catalogo_a[,2L], salida=.geo_catalogo_a[,3L], row.names=NULL)
}

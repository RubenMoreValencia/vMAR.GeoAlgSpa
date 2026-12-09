\name{geo_fundamentos}
\alias{geo_fundamentos}
\alias{geo_catalogo_fundamentos}
\title{Operaciones de fundamentos geométricos MP-F3-A}
\description{Ejecuta el motor científico nativo C23. Las matrices se convierten a orden por filas; los resultados se devuelven como vectores en dicho orden. Rotaciones activas y de mano derecha, ángulos en radianes, cuaterniones wxyz. Sin algoritmo sustituto en R.}
\usage{
geo_fundamentos(operacion, a, b = numeric())
geo_catalogo_fundamentos()
}
\arguments{
\item{operacion}{Nombre exacto de una operación del catálogo.}
\item{a}{Entrada numérica principal.}
\item{b}{Segunda entrada numérica, vacía si no corresponde.}
}
\value{Vector numérico para geo_fundamentos; data.frame con nombres, identificadores y dimensiones lógicas para geo_catalogo_fundamentos.}
\examples{
\dontrun{
geo_abrir()
geo_fundamentos("cross3", c(1,0,0), c(0,1,0))
geo_fundamentos("hamilton", c(0,1,0,0), c(0,0,1,0))
}
}

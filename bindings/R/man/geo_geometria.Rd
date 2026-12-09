\name{geo_geometria}
\alias{geo_geometria}
\alias{geo_catalogo_geometria}
\title{Geometría computacional y diferencial nativa MP-F3-D}
\usage{
geo_geometria(operacion, a, b = numeric())
geo_catalogo_geometria()
}
\arguments{
\item{operacion}{Nombre del catálogo geométrico.}
\item{a}{Entrada principal, vector o matriz en orden por filas.}
\item{b}{Segunda entrada numérica.}
}
\value{Vector numérico; el catálogo devuelve un data.frame.}
\description{Ejecuta las operaciones de geometría computacional y diferencial en el motor C23.}
\details{Las matrices se pasan por filas. Las proyecciones devuelven punto, parámetro y distancia. Las poses SE(3) se expresan como en geo_lie. Véase docs/API_MP_F3_D.md en la distribución C23.}
\examples{
\dontrun{
geo_abrir()
geo_geometria("project_line2", c(1,2), c(0,0,1,0))
}
}

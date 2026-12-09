\name{geo_integracion}
\alias{geo_integracion}
\alias{geo_catalogo_integracion}
\title{Integración operacional nativa MP-F3-E}
\usage{
geo_integracion(operacion, a, b = numeric())
geo_catalogo_integracion()
}
\arguments{
\item{operacion}{Nombre del catálogo de integración.}
\item{a}{Entrada principal, vector o matriz en orden por filas.}
\item{b}{Segunda entrada numérica.}
}
\value{Vector numérico; el catálogo devuelve un data.frame.}
\description{Compone transformaciones, sensibilidades, álgebra espacial y proximidad con el motor C23.}
\details{Tres poses SE(3) de catorce valores en orden de composición. Las tangentes son filas de 21 valores, tres twists derechos y dp. Véase docs/API_MP_F3_E.md.}
\examples{
\dontrun{
geo_abrir()
geo_integracion("chain_apply", rep(geo_lie("se3_identity",1),3), c(1,2,3))
}
}

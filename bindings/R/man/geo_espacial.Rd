\name{geo_espacial}
\alias{geo_espacial}
\alias{geo_catalogo_espacial}
\title{Álgebra espacial nativa MP-F3-C}
\usage{
geo_espacial(operacion, a, b = numeric())
geo_catalogo_espacial()
}
\arguments{
\item{operacion}{Nombre del catálogo espacial.}
\item{a}{Entrada principal, vector o matriz.}
\item{b}{Segunda entrada numérica.}
}
\value{Vector numérico o data.frame del catálogo.}
\description{Consume el motor C23 para movimiento, fuerza, inercia, energía y potencia.}

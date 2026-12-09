\name{geo_lie}
\alias{geo_lie}
\alias{geo_catalogo_lie}
\title{Operaciones de grupos geométricos y álgebras de Lie MP-F3-B}
\usage{geo_lie(operacion, a, b = numeric())
geo_catalogo_lie()}
\arguments{\item{operacion}{Nombre exacto del catálogo B.}\item{a}{Entrada numérica principal.}\item{b}{Segunda entrada numérica, vacía cuando no corresponde.}}
\value{Vector numérico nativo o data.frame del catálogo, respectivamente.}
\description{Consume C23, sin algoritmos sustitutivos. Matrices en orden por filas; ángulos en radianes; parte angular primero. Poses SE2: c,s,px,py,destino,origen. Poses SE3: R por filas, p, destino, origen.}
\examples{\dontrun{
geo_abrir()
geo_lie("se2_exp", c(0.3,1,2), c(1,2))
geo_lie("se3_jl", c(0.2,0,0,1,2,3))
}}

\name{geo_lie}
\alias{geo_lie}
\alias{geo_catalogo_lie}
\alias{geo_lie_jacobian_h}
\title{Operaciones de grupos geométricos y álgebras de Lie MP-F3-B}
\usage{geo_lie(operacion, a, b = numeric())
geo_catalogo_lie()
geo_lie_jacobian_h(grupo, x, right = FALSE)}
\arguments{\item{operacion}{Nombre exacto del catálogo B.}\item{a}{Entrada numérica principal.}\item{b}{Segunda entrada numérica, vacía cuando no corresponde.}\item{grupo}{Grupo Lie: so2, so3, se2 o se3.}\item{x}{Coordenadas del álgebra en radianes.}\item{right}{Si es TRUE, solicita el Jacobiano derecho.}}
\value{Vector numérico nativo, data.frame del catálogo o matriz de Jacobiano, según la función.}
\description{Consume C23, sin algoritmos sustitutivos. Matrices en orden por filas; ángulos en radianes; parte angular primero. Poses SE2: c,s,px,py,destino,origen. Poses SE3: R por filas, p, destino, origen. geo_lie_jacobian_h usa la exponencial matricial NA-H de NumAlg 1.3.0 con buffers de trabajo explícitos.}
\examples{\dontrun{
geo_abrir()
geo_lie("se2_exp", c(0.3,1,2), c(1,2))
geo_lie("se3_jl", c(0.2,0,0,1,2,3))
}}

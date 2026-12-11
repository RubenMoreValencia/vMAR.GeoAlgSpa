\name{geo_tarea}
\alias{geo_tarea}
\alias{geo_se3_error_pose}
\alias{geo_se3_log_diferencial}
\alias{geo_catalogo_tarea}
\title{Operadores geométricos para control de tarea GEO-H02}
\usage{
geo_tarea(operacion, a, b = numeric())
geo_se3_error_pose(referencia, actual)
geo_se3_log_diferencial(xi, lado = c("izquierda", "derecha"))
geo_catalogo_tarea()
}
\arguments{
  \item{operacion}{Operación exacta del catálogo GEO-H02.}
  \item{a}{Entrada plana numérica.}
  \item{b}{Segunda entrada, incluida la selección izquierda/derecha para dlog.}
  \item{referencia}{Pose de referencia SE(3) con marcos explícitos.}
  \item{actual}{Pose SE(3) actual con los mismos marcos.}
  \item{xi}{Twist principal [omega,v].}
  \item{lado}{Trivialización izquierda o derecha.}
}
\value{Vector numérico; el diferencial devuelve una matriz 6 por 6.}
\description{El error de pose es \eqn{\log(T_{ref}^{-1}T_{actual})}, expresado en el marco origen de referencia. El diferencial del log devuelve \eqn{J_l(xi)^{-1}} o \eqn{J_r(xi)^{-1}}. La carta principal admite norma angular menor que pi y rechaza el corte pi.}
\details{El diferencial izquierdo devuelve \eqn{J_l(xi)^{-1}}; el derecho devuelve \eqn{J_r(xi)^{-1}}. Las operaciones se ejecutan en el motor nativo C23.}

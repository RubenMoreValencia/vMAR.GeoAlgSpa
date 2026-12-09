\name{geo_operaciones}
\alias{geo_abrir}
\alias{geo_so3_exp}
\alias{geo_so3_log}
\alias{geo_se3_exp}
\alias{geo_se3_log}
\alias{geo_se3_componer}
\alias{geo_se3_invertir}
\alias{geo_se3_aplicar}
\alias{geo_se3_adjunto}
\alias{geo_cuaternion_normalizar}
\alias{geo_cuaternion_producto}
\alias{geo_cuaternion_a_so3}
\alias{geo_so3_a_cuaternion}
\title{Operaciones de SO(3), SE(3) y cuaterniones}
\description{Interfaces nativas del motor C23 con matrices de rotación, cuaterniones y transformaciones rígidas.}
\usage{
geo_abrir(ruta = Sys.getenv("VMAR_GEOALGSPA_LIB"))
geo_so3_exp(omega)
geo_so3_log(r)
geo_se3_exp(xi, marco_destino, marco_origen)
geo_se3_log(pose)
geo_se3_componer(a, b)
geo_se3_invertir(pose)
geo_se3_aplicar(pose, punto)
geo_se3_adjunto(pose)
geo_cuaternion_normalizar(q)
geo_cuaternion_producto(a, b)
geo_cuaternion_a_so3(q)
geo_so3_a_cuaternion(r)
}
\arguments{
\item{ruta}{Ruta de la biblioteca dinámica C23.}
\item{omega}{Vector de rotación, radianes.}
\item{r}{Matriz de rotación 3x3.}
\item{xi}{Twist [w,v], longitud seis, SI y radianes.}
\item{marco_destino}{ID entero positivo del marco destino.}
\item{marco_origen}{ID entero positivo del marco origen.}
\item{pose}{Estructura de pose con R, t, destino, origen.}
\item{a}{Pose o cuaternión izquierdo.}
\item{b}{Pose o cuaternión derecho.}
\item{punto}{Vector de tres coordenadas en marco origen.}
\item{q}{Cuaternión [w,x,y,z].}
}
\value{Vectores, matrices o estructuras con marcos según cada operación.}
\examples{
\dontrun{
geo_abrir()
R <- geo_so3_exp(c(0,0,pi/4))
print(geo_so3_log(R))
}
}

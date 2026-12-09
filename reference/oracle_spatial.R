# Referencia matematica independiente. El motor C se usa solo como observado.
validar_espacial_R <- function(n=64L,semilla=4309L,tolerancia=1e-11) {
  set.seed(semilla)
  skew <- function(v) matrix(c(0,-v[3],v[2],v[3],0,-v[1],-v[2],v[1],0),3,byrow=TRUE)
  plano <- function(m) as.double(t(m))
  filas <- list();indice <- 0L
  registrar <- function(k,nombre,a,b) {
    a <- as.numeric(a);b <- as.numeric(b)
    stopifnot(length(a)==length(b))
    error <- max(abs(a-b));limite <- tolerancia*(1+max(abs(b)))
    indice <<- indice+1L
    filas[[indice]] <<- data.frame(caso=k,prueba=nombre,error=error,tolerancia=limite,estado=if(is.finite(error)&&error<=limite)"PASS" else "FAIL")
  }
  for(k in seq_len(n)) {
    theta <- runif(1,-pi,pi);a <- rnorm(3);a <- a/sqrt(sum(a*a));K <- skew(a)
    R <- diag(3)+sin(theta)*K+(1-cos(theta))*(K%*%K);p <- rnorm(3)
    pose <- c(plano(R),p,1,2);X <- rbind(cbind(R,matrix(0,3,3)),cbind(skew(p)%*%R,R));D <- t(solve(X))
    v <- rnorm(6);f <- rnorm(6);w <- rnorm(6);m <- runif(1,.1,5);c <- rnorm(3)
    Q <- matrix(rnorm(9),3,3);S <- Q%*%t(Q);Ic <- sum(diag(S))*diag(3)-S;C <- skew(c)
    I <- rbind(cbind(Ic+m*C%*%t(C),m*C),cbind(m*t(C),m*diag(3)))
    ad <- rbind(cbind(skew(v[1:3]),matrix(0,3,3)),cbind(skew(v[4:6]),skew(v[1:3])))
    V <- geo_espacial("motion",pose,v);F <- geo_espacial("force",pose,f)
    I0 <- geo_espacial("inertia",c(m,c,plano(Ic)));IA <- geo_espacial("inertia_reframe",pose,I0)
    registrar(k,"motion",V,X%*%v);registrar(k,"force",F,D%*%f)
    registrar(k,"power",geo_espacial("power",V,F),sum(v*f))
    registrar(k,"cross_motion",geo_espacial("cross_motion",v,w),ad%*%w)
    registrar(k,"cross_force",geo_espacial("cross_force",v,f),-t(ad)%*%f)
    registrar(k,"inertia",I0,plano(I));registrar(k,"inertia_reframe",IA,plano(D%*%I%*%t(D)))
    registrar(k,"inertia_check",geo_espacial("inertia_check",I0),1)
    registrar(k,"momentum",geo_espacial("momentum",I0,v),I%*%v)
    registrar(k,"energy",geo_espacial("energy",I0,v),.5*sum(v*(I%*%v)))
    registrar(k,"energy_invariance",geo_espacial("energy",IA,V),.5*sum(v*(I%*%v)))
    registrar(k,"momentum_covariance",geo_espacial("momentum",IA,V),D%*%I%*%v)
  }
  do.call(rbind,filas)
}

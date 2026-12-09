# Independent base-R oracle: homogeneous matrix products and direct differentiation.
validar_integracion_R <- function(n=64L, semilla=6021L) {
  set.seed(semilla)
  geo <- vmar.geoalgspa::geo_integracion
  plano <- function(x) as.double(t(x))
  skew <- function(x) matrix(c(0,-x[3],x[2],x[3],0,-x[1],-x[2],x[1],0),3,byrow=TRUE)
  hat <- function(x) {H <- matrix(0,4,4);H[1:3,1:3] <- skew(x[1:3]);H[1:3,4] <- x[4:6];H}
  exp_ref <- function(x) {
    H <- hat(x);s <- max(0L,ceiling(log2(max(1,norm(H,"I")))));H <- H/2^s
    A <- K <- diag(4);for(i in seq_len(40L)){K <- K%*%H/i;A <- A+K}
    if(s>0L) for(i in seq_len(s)) A <- A%*%A;A
  }
  pack <- function(H,i,j) c(plano(H[1:3,1:3]),H[1:3,4],i,j)
  prod <- function(H) Reduce(`%*%`,H)
  ad <- function(H){R <- H[1:3,1:3];rbind(cbind(R,matrix(0,3,3)),cbind(skew(H[1:3,4])%*%R,R))}
  filas <- list();j <- 0L
  ck <- function(caso,prueba,a,b,tol=1e-10){
    a <- as.double(a);b <- as.double(b);stopifnot(length(a)==length(b));err <- max(abs(a-b));lim <- tol*(1+max(abs(b)));j <<- j+1L
    filas[[j]] <<- data.frame(caso=caso,prueba=prueba,error=err,tolerancia=lim,estado=if(is.finite(err)&&err<=lim)"PASS" else "FAIL")
  }
  for(k in seq_len(n)){
    H <- lapply(1:3,function(i)exp_ref(rnorm(6,sd=.4)))
    a <- unlist(lapply(1:3,function(i)pack(H[[i]],i,i+1L)),use.names=FALSE);T <- prod(H);p <- rnorm(3);y <- as.double(T%*%c(p,1))[1:3]
    J <- matrix(0,3,18)
    for(i in 1:3) for(q in 1:6){M <- H;M[[i]] <- H[[i]]%*%hat(diag(6)[,q]);J[,6*(i-1L)+q] <- (prod(M)%*%c(p,1))[1:3]}
    ck(k,"E15_compose",geo("chain_compose",a),pack(T,1,4));ck(k,"E15_apply",geo("chain_apply",a,p),y)
    ck(k,"E16_J",geo("chain_jacobian",a,p),plano(J))
    for(q in c(3L,6L)){
      D <- matrix(rnorm(q*21),q,21);ref <- J%*%t(D[,1:18])+T[1:3,1:3]%*%t(D[,19:21]);z <- geo(paste0("chain_tangents",q),c(a,p),plano(D))
      ck(k,paste0("E16_primal",q),z[1:3],y);ck(k,paste0("E16_AD",q),z[-(1:3)],as.double(ref))
      h <- 1e-5;fd <- matrix(0,3,q)
      for(i in seq_len(q)){
        Hp <- Hm <- H
        for(m in 1:3){xi <- D[i,6*(m-1L)+1:6];Hp[[m]] <- H[[m]]%*%exp_ref(h*xi);Hm[[m]] <- H[[m]]%*%exp_ref(-h*xi)}
        fd[,i] <- ((prod(Hp)%*%c(p+h*D[i,19:21],1)-prod(Hm)%*%c(p-h*D[i,19:21],1))/(2*h))[1:3]
      }
      ck(k,paste0("E16_FD",q),z[-(1:3)],as.double(fd),2e-8)
    }
    m <- 1+runif(1);S <- skew(rnorm(3,sd=.2));I <- rbind(cbind(diag(3)+m*S%*%t(S),m*S),cbind(m*t(S),m*diag(3)));v <- rnorm(6);f <- rnorm(6);X <- ad(T);Xi <- solve(X);va <- X%*%v;fa <- t(Xi)%*%f;IA <- t(Xi)%*%I%*%Xi
    z <- geo("chain_spatial",a,c(v,f,plano(I)));ck(k,"E17_motion",z[1:6],va);ck(k,"E17_force",z[7:12],fa);ck(k,"E17_inertia",z[13:48],plano(IA));ck(k,"E17_momentum",z[49:54],t(Xi)%*%I%*%v);ck(k,"E17_power",z[55],sum(v*f));ck(k,"E17_energy",z[56],.5*sum(v*(I%*%v)))
    s <- rnorm(3);b <- rnorm(3);d <- b-s;u <- sum((y-s)*d)/sum(d*d);t <- min(1,max(0,u));q <- s+t*d;P <- if(u>0&&u<1)tcrossprod(d)/sum(d*d) else matrix(0,3,3);Jq <- P%*%J;g <- 2*(y-q)%*%(J-Jq)
    z <- geo("chain_proximity",a,c(p,s,b));ck(k,"E18_projection",z[1:8],c(y,q,t,sum((y-q)^2)));ck(k,"E18_Jq",z[9:62],plano(Jq));ck(k,"E18_gradient",z[63:80],g)
  }
  do.call(rbind,filas)
}

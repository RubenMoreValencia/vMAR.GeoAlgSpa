# Independent base-R reference; production calls through explicit namespace.
validar_geometria_R <- function(n=64L, semilla=4311L) {
  set.seed(semilla)
  geo <- vmar.geoalgspa::geo_geometria
  skew <- function(x) matrix(c(0,-x[3],x[2],x[3],0,-x[1],-x[2],x[1],0),3,byrow=TRUE)
  plano <- function(x) as.double(t(x))
  norma <- function(x) sqrt(sum(x*x))
  exp_ref <- function(x,dim) {
    # Taylor for a bounded homogeneous algebra element, with scaling/squaring.
    H <- matrix(0,dim+1L,dim+1L)
    if(dim==2L) H[1:2,1:2] <- matrix(c(0,-x[1],x[1],0),2,byrow=TRUE) else H[1:3,1:3] <- skew(x[1:3])
    H[seq_len(dim),dim+1L] <- tail(x,dim)
    s <- max(0L,ceiling(log2(max(1,norm(H,"I")))))
    H <- H/2^s; A <- diag(dim+1L); K <- A
    for(i in seq_len(40L)){K <- K%*%H/i; A <- A+K}
    if(s>0L) for(i in seq_len(s)) A <- A%*%A
    A
  }
  pack <- function(H) {
    d <- nrow(H)-1L
    if(d==2L) c(H[1,1],H[2,1],H[1:2,3],1,2) else c(plano(H[1:3,1:3]),H[1:3,4],1,2)
  }
  filas <- list(); j <- 0L
  registrar <- function(k,nombre,a,b,atol=1e-10) {
    a <- as.numeric(a); b <- as.numeric(b); stopifnot(length(a)==length(b))
    err <- max(abs(a-b)); lim <- atol*(1+max(abs(b))); j <<- j+1L
    filas[[j]] <<- data.frame(caso=k,prueba=nombre,error=err,tolerancia=lim,estado=if(is.finite(err)&&err<=lim)"PASS" else "FAIL")
  }
  for(k in seq_len(n)) {
    for(dim in 2:3) {
      a <- rnorm(dim); d <- rnorm(dim); x <- rnorm(dim); v <- rnorm(dim); c <- rnorm(dim)
      t <- sum((x-a)*d)/sum(d*d); P <- tcrossprod(d)/sum(d*d)
      for(tipo in c("line","segment","plane")) {
        b <- c(a,if(tipo=="segment")a+d else d)
        tt <- if(tipo=="segment")min(1,max(0,t)) else t
        q <- if(tipo=="plane")x-tt*d else a+tt*d
        J <- if(tipo=="plane")diag(dim)-P else if(tipo=="segment"&&(t<0||t>1))matrix(0,dim,dim) else P
        registrar(k,paste0("E11_project_",tipo,dim),geo(paste0("project_",tipo,dim),x,b),c(q,tt,norma(x-q)))
        registrar(k,paste0("E13_jac_",tipo,dim),geo(paste0("jac_",tipo,dim),x,b),plano(J))
      }
      M <- cbind(d,-v); par <- qr.solve(M,c-a); p <- a+par[1]*d;q <- c+par[2]*v;dist <- norma(p-q)
      registrar(k,paste0("E11_lines",dim),geo(paste0("lines",dim),c(a,d),c(c,v)),c(if(dist<=1e-12*max(1,norma(c-a)))1 else 4,p,q,dist),2e-9)
      sinang <- sqrt(max(0,1-(sum(d*v)/(norma(d)*norma(v)))^2))
      registrar(k,paste0("E12_condition",dim),geo(paste0("line_condition",dim),d,v),c(sinang,2),1e-9)
    }
    a <- rnorm(3); d <- rnorm(3); b <- rnorm(3); normal <- rnorm(3); m <- rnorm(3)
    p <- a+d*sum(normal*(b-a))/sum(normal*d)
    registrar(k,"E11_line_plane",geo("line_plane3",c(a,d),c(b,normal)),c(1,p))
    z <- geo("planes3",c(a,normal),c(b,m)); w <- as.vector(skew(normal)%*%m);w <- w/norma(w)
    registrar(k,"E11_planes_class",z[1],1); registrar(k,"E11_planes_residual",c(sum(normal*(z[2:4]-a)),sum(m*(z[2:4]-b))),c(0,0)); registrar(k,"E11_planes_direction",z[5:7],w)
    f <- runif(1); theta <- runif(1,-2,2); delta <- runif(1,-3,3)
    registrar(k,"E14_so2",geo("interp_so2",c(cos(theta),sin(theta)),c(cos(theta+delta),sin(theta+delta),f)),c(cos(theta+f*delta),sin(theta+f*delta)))
    for(dim in 2:3) {
      x <- rnorm(if(dim==2L)3 else 6); d <- rnorm(length(x)); ang <- if(dim==2L)1L else 3L
      d[seq_len(ang)] <- d[seq_len(ang)]*2/max(2,norma(d[seq_len(ang)]))
      A <- exp_ref(x,dim); B <- A%*%exp_ref(d,dim); F <- A%*%exp_ref(f*d,dim)
      op <- paste0("interp_se",dim)
      registrar(k,paste0("E14_se",dim),geo(op,pack(A),c(pack(B),f)),pack(F))
      registrar(k,paste0("E14_endpoint0_",dim),geo(op,pack(A),c(pack(B),0)),pack(A))
      registrar(k,paste0("E14_endpoint1_",dim),geo(op,pack(A),c(pack(B),1)),pack(B))
      if(dim==3L) registrar(k,"E14_so3",geo("interp_so3",plano(A[1:3,1:3]),c(plano(B[1:3,1:3]),f)),plano(F[1:3,1:3]))
    }
    H <- exp_ref(rnorm(6),3L); R <- H[1:3,1:3]; p <- rnorm(3); y <- as.vector(R%*%p+H[1:3,4]);dirs <- matrix(rnorm(54),6,9)
    for(right in 0:1){
      a <- c(pack(H),p,right); J <- if(right==1)cbind(-R%*%skew(p),R) else cbind(-skew(y),diag(3))
      registrar(k,paste0("E13_point_jac_",right),geo("point_jacobian",a),plano(J))
      tan <- dirs[,1:6,drop=FALSE]%*%t(J)+dirs[,7:9,drop=FALSE]%*%t(R)
      for(kdir in c(3,6)) {
        got <- geo(paste0("point_tangents",kdir),a,plano(dirs[seq_len(kdir),,drop=FALSE]))
        registrar(k,paste0("E13_AD_",kdir,"_",right),got,c(y,plano(tan[seq_len(kdir),,drop=FALSE])))
      }
      h <- 1e-5; fd <- matrix(0,6,3)
      for(i in 1:6){d <- dirs[i,];U <- exp_ref(h*d[1:6],3L);V <- exp_ref(-h*d[1:6],3L);P <- if(right)H%*%U else U%*%H;M <- if(right)H%*%V else V%*%H; fd[i,] <- (as.vector(P%*%c(p+h*d[7:9],1))[1:3]-as.vector(M%*%c(p-h*d[7:9],1))[1:3])/(2*h)}
      registrar(k,paste0("E13_fd_",right),got[-(1:3)],plano(fd),2e-8)
    }
  }
  registrar(0,"E12_segments_overlap",geo("segments2",c(0,0,2,0),c(1,0,3,0)),c(5,1,0,2,0))
  registrar(0,"E12_segments_cross",geo("segments2",c(0,0,2,0),c(1,-1,1,1)),c(1,1,0,1,0))
  registrar(0,"E12_segment_pair3",geo("segment_pair3",c(0,0,0,2,0,0),c(1,-1,2,1,1,2)),c(4,1,0,0,1,0,2,2))
  registrar(0,"E12_segment_pair2",geo("segment_pair2",c(0,0,0,0),c(1,0,2,0)),c(6,0,0,1,0,1))
  registrar(0,"E12_line_indeterminate",geo("lines2",c(0,0,1,0),c(0,0,1,1e-14))[1],7)
  registrar(0,"E12_quaternion",geo("interp_quat",c(1,0,0,0),c(0,0,0,1,.5)),c(sqrt(.5),0,0,sqrt(.5)))
  registrar(0,"E12_segment_kink",tryCatch({geo("jac_segment2",c(0,0),c(0,0,1,0));0},error=function(e)as.integer(grepl("Estado C23.*4",conditionMessage(e)))),1)
  do.call(rbind,filas)
}

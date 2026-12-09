# Independent base-R boundary references for 1.0.0; no native reference math.
validar_final_R <- function() {
  lie <- vmar.geoalgspa::geo_lie
  espacial <- vmar.geoalgspa::geo_espacial
  geo <- vmar.geoalgspa::geo_geometria
  integ <- vmar.geoalgspa::geo_integracion
  plano <- function(x) as.double(t(x))
  skew <- function(x) matrix(c(0,-x[3],x[2],x[3],0,-x[1],-x[2],x[1],0),3,byrow=TRUE)
  hat <- function(x) {H <- matrix(0,4,4);H[1:3,1:3] <- skew(x[1:3]);H[1:3,4] <- x[4:6];H}
  expm_ref <- function(A) {
    s <- max(0L,ceiling(log2(max(1,norm(A,"I")))));A <- A/2^s
    M <- K <- diag(nrow(A));for(i in seq_len(60L)){K <- K%*%A/i;M <- M+K}
    if(s>0L) for(i in seq_len(s)) M <- M%*%M
    M
  }
  rot_ref <- function(w) {
    a <- max(abs(w));if(a==0)return(diag(3));theta <- a*sqrt(sum((w/a)^2))
    K <- skew(w/theta);diag(3)+sin(theta)*K+2*sin(theta/2)^2*(K%*%K)
  }
  pack <- function(H,i,j) c(plano(H[1:3,1:3]),H[1:3,4],i,j)
  filas <- list(); j <- 0L
  ck <- function(prueba,a,b,tol=2e-12) {
    a <- as.double(a);b <- as.double(b);stopifnot(length(a)==length(b));err <- max(abs(a-b));lim <- tol*(1+max(abs(b)));j <<- j+1L
    filas[[j]] <<- data.frame(prueba=prueba,error=err,tolerancia=lim,estado=if(is.finite(err)&&err<=lim)"PASS" else "FAIL",tipo="contraste")
  }
  reject <- function(prueba,f,estado) {
    msg <- tryCatch({f();"accepted"},error=function(e)conditionMessage(e))
    j <<- j+1L;ok <- identical(msg,paste0("Estado C23 vMAR.GeoAlgSpa: ",estado))
    filas[[j]] <<- data.frame(prueba=prueba,error=as.double(!ok),tolerancia=0,estado=if(ok)"PASS" else "FAIL",tipo="rechazo")
  }
  for(axis in list(c(1,0,0),c(0,1,0),c(0,0,1),c(1,-2,3)/sqrt(14))) {
    for(theta in c(0,1e-150,1e-12,1e-8,1e-3,pi-1e-8,pi-1e-12,pi,pi+1e-12,pi+1e-8,2*pi)) {
      w <- theta*axis; R_ref <- rot_ref(w);r <- lie("so3_exp",w)
      ck("F01_SO3_exp",r,plano(R_ref));ck("F01_SO3_log_rotation",rot_ref(lie("so3_log",r)),R_ref)
      xi <- c(w,.2,-.4,.1);H <- expm_ref(hat(xi));pose <- lie("se3_exp",xi,c(1,2))
      ck("F01_SE3_exp",pose,pack(H,1,2));ck("F01_SE3_log_pose",expm_ref(hat(lie("se3_log",pose))),H)
    }
  }
  for(theta in c(0,1e-12,1e-6,.1,pi-1e-8,pi,2*pi-1e-8,2*pi)) {
    x <- c(theta,0,0,.2,-.3,.5);K <- skew(x[1:3]);A <- rbind(cbind(K,matrix(0,3,3)),cbind(skew(x[4:6]),K))
    for(side in c("se3_jl","se3_jr")) {
      B <- matrix(0,12,12);B[1:6,1:6] <- if(side=="se3_jl") A else -A;B[1:6,7:12] <- diag(6)
      ck("F02_phi1",lie(side,x),plano(expm_ref(B)[1:6,7:12]))
    }
  }
  reject("F02_beyond_2pi",function()lie("se3_jl",c(2*pi+1e-5,0,0,0,0,0)),6)
  for(m in c(1e-120,1,1e120)) for(ic0 in list(matrix(0,3,3),diag(c(0,1,1)),diag(c(1,1,2)),diag(3))) {
    c0 <- c(.25,-.5,1);K <- skew(c0);I_ref <- rbind(cbind(ic0+K%*%t(K),K),cbind(t(K),diag(3)))
    I <- espacial("inertia",c(m,c0,plano(m*ic0)));v <- 1:6
    ck("F03_inertia_scaled",I/m,plano(I_ref));ck("F03_check",espacial("inertia_check",I),1);ck("F03_energy_scaled",espacial("energy",I,v)/m,.5*sum(v*(I_ref%*%v)))
  }
  reject("F03_negative_mass",function()espacial("inertia",c(-1,0,0,0,plano(diag(3)))),4)
  for(scale in c(1e-300,1,1e300)) for(s in c(0,1e-14,5e-13,2e-12,1e-10,1e-4,1)) {
    seno <- s/sqrt(1+s*s);cl <- if(s==0)0 else if(seno<=1e-12)1 else 2
    ck("F04_condition",geo("line_condition2",c(scale,0),c(scale,scale*s)),c(seno,cl),1e-15)
  }
  for(t in c(-1,-1e-10,1e-10,.5,1-1e-10,1+1e-10,2)) ck("F05_segment_region",geo("jac_segment3",c(t,2,3),c(0,0,0,1,0,0)),plano(diag(c(as.double(t>0&&t<1),0,0))))
  for(t in c(0,1)) reject("F05_kink",function()geo("jac_segment3",c(t,2,3),c(0,0,0,1,0,0)),4)
  ck("F05_collapsed",geo("jac_segment3",c(1,2,3),rep(0,6)),rep(0,9))
  for(a in c(1e-12,.2,pi-1e-12,pi)) {
    xs <- list(c(a,0,0,.1,.2,.3),c(0,a,0,-.1,.4,.2),c(0,0,a,.2,-.3,.1)); H <- lapply(xs,function(x)expm_ref(hat(x)))
    chain <- unlist(lapply(1:3,function(i)pack(H[[i]],i,i+1)),use.names=FALSE);p <- c(1,2,3);prod <- function(M)Reduce(`%*%`,M)
    ck("F06_compose",integ("chain_compose",chain),pack(prod(H),1,4));J <- matrix(0,3,18)
    for(i in 1:3) for(k in 1:6) {M <- H;M[[i]] <- H[[i]]%*%hat(diag(6)[,k]);J[,6*(i-1)+k] <- (prod(M)%*%c(p,1))[1:3]}
    ck("F06_jacobian",integ("chain_jacobian",chain,p),plano(J))
  }
  do.call(rbind,filas)
}

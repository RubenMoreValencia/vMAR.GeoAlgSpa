test_that("GEO-H02 task pose error and log differential are exposed", {
 ruta <- Sys.getenv("VMAR_GEOALGSPA_LIB")
 if (!file.exists(ruta)) {if(Sys.getenv("VMAR_GEO_REQUIRE_NATIVE")=="1") stop("Motor requerido");skip("Motor no instalado")}
 geo_abrir(ruta)
 expect_equal(nrow(geo_catalogo_tarea()),2L)
 ref <- geo_se3_exp(rep(0,6),7L,7L)
 xi <- c(.2,-.1,.05,.3,-.4,.2)
 actual <- geo_se3_exp(xi,7L,7L)
 expect_equal(geo_se3_error_pose(ref,actual),xi,tolerance=2e-12)
 for(lado in c("izquierda","derecha")) {
   d <- geo_se3_log_diferencial(xi,lado)
   expect_equal(dim(d),c(6L,6L))
   j <- matrix(geo_lie(if(lado=="derecha")"se3_jr" else "se3_jl",xi),6L,byrow=TRUE)
   expect_equal(j %*% d,diag(6),tolerance=2e-11)
 }
 expect_error(geo_se3_log_diferencial(c(pi,0,0,0,0,0),"derecha"),"Estado C23.*4")
 expect_error(geo_se3_error_pose(ref,geo_se3_exp(rep(0,6),7L,8L)),"Estado C23.*3")
})

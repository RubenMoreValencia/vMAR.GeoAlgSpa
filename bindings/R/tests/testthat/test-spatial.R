test_that("registered spatial adapter preserves power and energy", {
  ruta <- Sys.getenv("VMAR_GEOALGSPA_LIB")
  if (!file.exists(ruta)) {if(Sys.getenv("VMAR_GEO_REQUIRE_NATIVE")=="1") stop("Motor requerido");skip("Motor no instalado")}
  geo_abrir(ruta)
  expect_equal(nrow(geo_catalogo_espacial()),10L)
  t <- geo_lie("se3_exp",c(.2,.1,-.1,1,2,3),c(1,2))
  v <- c(1,2,3,4,5,6); f <- c(6,5,4,3,2,1)
  a <- geo_espacial("motion",t,v); b <- geo_espacial("force",t,f)
  expect_equal(sum(a*b),sum(v*f),tolerance=1e-12)
  I <- geo_espacial("inertia",c(2,.1,.2,.3,as.vector(diag(3))))
  IA <- geo_espacial("inertia_reframe",t,I)
  expect_equal(geo_espacial("energy",IA,a),geo_espacial("energy",I,v),tolerance=1e-12)
  expect_error(geo_espacial("inertia",c(-1,rep(0,12))),"Estado C23.*4")
})

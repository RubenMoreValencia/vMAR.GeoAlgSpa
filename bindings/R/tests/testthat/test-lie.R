test_that("grupos y Lie llaman al motor C23", {
  ruta <- Sys.getenv("VMAR_GEOALGSPA_LIB")
  if (!nzchar(ruta) || !file.exists(ruta)) {
    if (identical(Sys.getenv("VMAR_GEO_REQUIRE_NATIVE"),"1")) stop("Motor C23 requerido para el gate.")
    skip("Motor C23 no instalado")
  }
  geo_abrir(ruta)
  expect_equal(nrow(geo_catalogo_lie()),40L)
  for (g in c("so2","so3","se2","se3")) {
    x <- switch(g, so2=.2, so3=c(.2,.3,.4), se2=c(.2,1,2), se3=c(.2,0,0,1,2,3))
    expect_equal(geo_lie(paste0(g,"_vee"),geo_lie(paste0(g,"_hat"),x)),x)
    expect_equal(geo_lie(paste0(g,"_jr"),x),geo_lie(paste0(g,"_jl"),-x))
  }
  p <- geo_lie("se2_exp",c(.2,1,2),c(10,20))
  q <- geo_lie("se2_inverse",p)
  expect_equal(q[5:6],c(20,10))
  expect_equal(geo_lie("se2_compose",p,q),c(1,0,0,0,10,10),tolerance=1e-12)
  expect_error(geo_lie("se2_compose",p,p),"Estado C23.*3")
  expect_error(geo_lie("se3_jl",c(7,0,0,0,0,0)),"Estado C23.*6")
})

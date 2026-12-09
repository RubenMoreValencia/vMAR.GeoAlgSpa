test_that("SO3 y SE3 usan el motor C23", {
  ruta <- Sys.getenv("VMAR_GEOALGSPA_LIB")
  if (!nzchar(ruta) || !file.exists(ruta)) {
    if (identical(Sys.getenv("VMAR_GEO_REQUIRE_NATIVE"),"1")) stop("Motor C23 requerido para el gate.")
    skip("Motor C23 no instalado")
  }
  geo_abrir(ruta)
  w <- c(.1,-.2,.3)
  expect_equal(geo_so3_log(geo_so3_exp(w)), w, tolerance=1e-12)
  x <- c(.1,-.2,.3,1,2,3)
  pose <- geo_se3_exp(x,10L,20L)
  expect_equal(geo_se3_log(pose), x, tolerance=1e-12)
  id <- geo_se3_componer(pose, geo_se3_invertir(pose))
  expect_equal(id$R, diag(3), tolerance=1e-12)
  expect_equal(id$t,c(0,0,0),tolerance=1e-12)
})

test_that("registered geometry adapter and differential contracts", {
  ruta <- Sys.getenv("VMAR_GEOALGSPA_LIB")
  if (!file.exists(ruta)) {if(Sys.getenv("VMAR_GEO_REQUIRE_NATIVE")=="1") stop("Motor requerido");skip("Motor no instalado")}
  geo_abrir(ruta)
  expect_equal(nrow(geo_catalogo_geometria()),29L)
  expect_equal(geo_geometria("project_line2",c(1,2),c(0,0,1,0)),c(1,0,1,2))
  expect_equal(geo_geometria("segments2",c(0,0,2,0),c(1,0,3,0)),c(5,1,0,2,0))
  expect_error(geo_geometria("jac_segment2",c(0,0),c(0,0,1,0)),"Estado C23.*4")
  pose <- geo_lie("se3_identity",1)
  j <- geo_geometria("point_jacobian",c(pose,1,2,3,1))
  expect_equal(j,c(0,3,-2,1,0,0,-3,0,1,0,1,0,2,-1,0,0,0,1))
})

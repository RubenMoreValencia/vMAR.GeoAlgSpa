test_that("Final native catalog and registered interfaces", {
  ruta <- Sys.getenv("VMAR_GEOALGSPA_LIB")
  if (!file.exists(ruta)) {if(Sys.getenv("VMAR_GEO_REQUIRE_NATIVE")=="1") stop("Motor requerido");skip("Motor no instalado")}
  geo_abrir(ruta)
  expect_identical(as.character(utils::packageVersion("vmar.geoalgspa")),"1.1.0")
  expect_equal(c(nrow(geo_catalogo_fundamentos()),nrow(geo_catalogo_lie()),nrow(geo_catalogo_espacial()),nrow(geo_catalogo_geometria()),nrow(geo_catalogo_integracion()),nrow(geo_catalogo_tarea())),c(37,40,10,29,7,2))
  reg <- getDLLRegisteredRoutines(getLoadedDLLs()[["vmar.geoalgspa"]])
  expect_true(all(c("geo_legacy","geo_a","geo_b","geo_c","geo_d","geo_e","geo_f") %in% names(reg$.C)))
  expect_error(geo_lie("se3_jl",c(2*pi+1e-5,0,0,0,0,0)),"Estado C23.*6")
  expect_error(geo_geometria("jac_segment3",c(0,2,3),c(0,0,0,1,0,0)),"Estado C23.*4")
})

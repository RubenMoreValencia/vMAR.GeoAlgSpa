test_that("registered E adapter, chain and capacities", {
 ruta <- Sys.getenv("VMAR_GEOALGSPA_LIB")
 if (!file.exists(ruta)) {if(Sys.getenv("VMAR_GEO_REQUIRE_NATIVE")=="1") stop("Motor requerido");skip("Motor no instalado")}
 geo_abrir(ruta)
 expect_equal(nrow(geo_catalogo_integracion()),7L)
 p <- rep(geo_lie("se3_identity",1),3)
 expect_equal(geo_integracion("chain_apply",p,c(1,2,3)),c(1,2,3))
 expect_equal(geo_integracion("chain_compose",p),p[1:14])
 expect_equal(length(geo_integracion("chain_jacobian",p,c(1,2,3))),54L)
 expect_error(geo_integracion("chain_compose",p[-1]),"Dimensiones")
 f <- system.file("extdata","e19_fixture.txt",package="vmar.geoalgspa")
 expect_true(file.exists(f))
 for(line in readLines(f)){
   z <- as.double(strsplit(line," +")[[1L]]);id <- as.integer(z[1L]);ac <- as.integer(z[2L]);bc <- as.integer(z[3L]);oc <- as.integer(z[4L]);rest <- z[-(1:4)];op <- geo_catalogo_integracion()$operacion[id]
   got <- geo_integracion(op,rest[seq_len(ac)],rest[ac+seq_len(bc)])
   ref <- rest[ac+bc+seq_len(oc)];expect_true(all(abs(got-ref)<=1e-12*(1+abs(ref))))
 }
 p[28] <- 2;expect_error(geo_integracion("chain_compose",p),"Estado C23.*3")
})

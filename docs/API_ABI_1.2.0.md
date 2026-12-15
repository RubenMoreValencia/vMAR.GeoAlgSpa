# API y ABI — candidato GeoAlgSpa 1.2.0

Estado: especificación de candidato. La aceptación de compilación, compatibilidad y ejecución sigue pendiente.

## Adición nativa

```c
vmar_geo_status vmar_geo_lie_jacobian_h_workspace(
    vmar_geo_group group, size_t *matrix_doubles,
    size_t *workspace_doubles, size_t *index_entries);

vmar_geo_status vmar_geo_lie_jacobian_h(
    vmar_geo_group group, const double *x, size_t x_count, int right,
    double *out, size_t out_count, double *workspace,
    size_t workspace_capacity, size_t *index_workspace,
    size_t index_capacity, size_t iteration_budget);
```

Group ids: `SO2=1`, `SO3=2`, `SE2=3`, `SE3=4`; tangent lengths and output dimensions are 1, 3, 3 and 6. Input and output matrices use binary64, row-major layout. `right=0` computes `phi1(ad_x)`; `right=1` computes `phi1(-ad_x)`. Angular domain is the existing `||omega|| <= 2*pi`. Query capacities before allocating buffers. On an error the caller's output is not committed.

## Additive G bridge

The G protocol is independent of B and has ABI `10000`. Its exact exported symbols and integer bridge signatures are in [`FFI_G_1_0_LOCK.csv`](FFI_G_1_0_LOCK.csv). The bridge adapts the C size-based workspace contract to `.C`/ctypes and internally owns a bounded 256-entry `size_t` index buffer; the typed C API leaves both work buffers with its caller.

## Compatibility and provider

All previous public operations remain present, the previous B protocol is unchanged, and native SOVERSION stays at 0. This statement is based on source review only; a binary symbol comparison has not yet been run. The required NumAlg source revision is [`NUMALG_REVISION.txt`](NUMALG_REVISION.txt), with source blobs in [`NUMALG_SOURCE_LOCK.csv`](NUMALG_SOURCE_LOCK.csv). No release/tag or acceptance result is implied by these candidate documents.

El inventario esperado de símbolos públicos está en [API_SYMBOLS_1.2.0.txt](API_SYMBOLS_1.2.0.txt). El inventario de GEO-H02 se conserva para su verificador histórico.

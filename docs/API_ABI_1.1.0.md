# Addendum API/ABI — vMAR.GeoAlgSpa 1.1.0 candidata

Este addendum amplía vMAR.GeoAlgSpa 1.0.0. Los protocolos A–E, sus 123 operaciones, sus formas, contratos y símbolos permanecen sin cambios. Se conserva `SOVERSION=0` y el ABI nativo anterior. La dependencia NumAlg permanece fijada en 1.2.0.

## Símbolos tipados GEO-H02

```c
vmar_geo_status vmar_geo_se3_pose_error(
    const vmar_geo_se3 *reference,
    const vmar_geo_se3 *actual,
    double out[6]);

vmar_geo_status vmar_geo_se3_log_differential(
    const double xi[6],
    int right,
    double out[36]);
```

`pose_error` exige que las dos poses tengan iguales `to_frame` y `from_frame`; retorna `Log(reference^{-1} actual)` en el orden `[omega,v]`. `log_differential` acepta `right=0` para `J_l^{-1}` y `right=1` para `J_r^{-1}`. La norma angular debe ser menor que π. El estado 4 indica el corte no diferenciable π y el estado 6 un argumento fuera de la carta principal. El resultado se escribe de forma atómica.

## Transporte F independiente

`vmar_geo_f_abi()` devuelve 10000. `vmar_geo_f_sizes`, `vmar_geo_f_eval` y `vmar_geo_f_bridge` aplican el mismo contrato de tamaños lógicos y errores explícitos usado por A–E. El protocolo F se añade sin cambiar el significado ni el máximo de operación de los protocolos antiguos.

| ID F | Nombre | `a` | `b` | Salida | ABI |
|---:|---|---:|---:|---:|---:|
| 1 | `se3_pose_error` | 14 | 14 | 6 | 10000 |
| 2 | `se3_log_differential` | 6 | 1 | 36 | 10000 |

Pose plana: `R[9]` por filas, `p[3]`, `to`, `from`. Los marcos son doubles enteros positivos representables como uint32. El selector `right` debe ser exactamente 0 o 1. Matrices de salida por filas.

## Recuento previsto

El lock `evidence/public_symbols.txt` enumera 113 símbolos (107 de 1.0.0 más seis del contrato/transporte F); `docs/FFI_F_1_0_LOCK.csv` añade las dos operaciones del protocolo F al total de 125. El cotejo de aceptación comunicado en macOS confirmó 113/113 símbolos, 123/123 formas A–E y 2/2 formas F. Los contratos A–E permanecen intactos.

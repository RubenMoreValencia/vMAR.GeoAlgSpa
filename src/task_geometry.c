#include "geo_internal.h"
#include <vmar_numalg/factorization.h>
#include <vmar_numalg/linear.h>

vmar_geo_status vmar_geo_se3_pose_error(const vmar_geo_se3 *reference,
                                         const vmar_geo_se3 *actual,
                                         double out[6]) {
    if (!reference || !actual || !out) return VMAR_GEO_ERR_ARGUMENT;
    if (reference->to_frame != actual->to_frame ||
        reference->from_frame != actual->from_frame) return VMAR_GEO_ERR_FRAME;
    vmar_geo_se3 inv, relative;
    double z[6];
    GTRY(vmar_geo_se3_inverse(reference, &inv));
    GTRY(vmar_geo_se3_compose(&inv, actual, &relative));
    GTRY(vmar_geo_se3_log(&relative, z));
    memcpy(out, z, sizeof z);
    return VMAR_GEO_OK;
}

vmar_geo_status vmar_geo_se3_log_differential(const double xi[6], int right,
                                               double out[36]) {
    if (!xi || !out || (right != 0 && right != 1)) return VMAR_GEO_ERR_ARGUMENT;
    if (!finite_arr(xi, 6)) return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());
    double theta;
    GTRY(length(xi, 3, &theta));
    const double pi = acos(-1.0);
    const double cut = 64.0 * DBL_EPSILON * pi;
    if (theta > pi + cut) return VMAR_GEO_ERR_RANGE;
    if (fabs(theta - pi) <= cut) return VMAR_GEO_ERR_GEOMETRY;

    double jac[36], lu[36], eye[36] = {0}, inverse[36];
    size_t perm[6], real_need = 0, index_need = 0;
    GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SE3, xi, 6, right, jac, 36));
    memcpy(lu, jac, sizeof lu);
    for (size_t i = 0; i < 6; ++i) eye[i * 6 + i] = 1.0;
    NTRY(vmar_nab_workspace_required(6, 6, 6, &real_need, &index_need));
    double real_work[2048];
    size_t index_work[128];
    if (real_need > sizeof real_work / sizeof real_work[0] ||
        index_need > sizeof index_work / sizeof index_work[0]) return VMAR_GEO_ERR_CAPACITY;
    vmar_na_work work = {{real_work, 2048}, index_work, 128};
    vmar_na_perm_mut p = {perm, 6, 6};
    vmar_na_status status = vmar_nab_lu(nm(jac, 6, 6), nmm(lu, 6, 6), p, work);
    if (status != VMAR_NA_OK) return geo_na_status(status);
    vmar_na_perm cp = {perm, 6, 6};
    status = vmar_nab_lu_solve(nm(lu, 6, 6), cp, nm(eye, 6, 6),
                               nmm(inverse, 6, 6), work);
    if (status != VMAR_NA_OK) return geo_na_status(status);
    if (!finite_arr(inverse, 36)) return VMAR_GEO_ERR_RANGE;
    memcpy(out, inverse, sizeof inverse);
    return VMAR_GEO_OK;
}

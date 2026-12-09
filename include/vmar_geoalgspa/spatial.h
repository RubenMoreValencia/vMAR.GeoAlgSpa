#ifndef VMAR_GEO_SPATIAL_H
#define VMAR_GEO_SPATIAL_H
#include "geoalgspa.h"
#ifdef __cplusplus
extern "C" {
#endif
/* C: angular-first motion [omega,v] and force [moment,f]. SI, row-major.
 * Pose T_AB maps B to A. Untagged operands must be expressed in B.
 * Inputs finite; fixed-size buffers; staged outputs. Inertia m>0, physical
 * central inertia (symmetric; triangle inequalities), tolerance 1e-12.
 * C ABI independent of A/B. */
vmar_geo_status vmar_geo_spatial_motion(const vmar_geo_se3 *t,const double v[6],double out[6]);
vmar_geo_status vmar_geo_spatial_force(const vmar_geo_se3 *t,const double f[6],double out[6]);
vmar_geo_status vmar_geo_spatial_cross_motion(const double v[6],const double w[6],double out[6]);
vmar_geo_status vmar_geo_spatial_cross_force(const double v[6],const double f[6],double out[6]);
vmar_geo_status vmar_geo_spatial_inertia(double mass,const double center[3],const double central[9],double out[36]);
vmar_geo_status vmar_geo_spatial_inertia_check(const double inertia[36]);
vmar_geo_status vmar_geo_spatial_inertia_reframe(const vmar_geo_se3 *t,const double inertia[36],double out[36]);
vmar_geo_status vmar_geo_spatial_momentum(const double inertia[36],const double v[6],double out[6]);
vmar_geo_status vmar_geo_spatial_energy(const double inertia[36],const double v[6],double *out);
vmar_geo_status vmar_geo_spatial_power(const double v[6],const double f[6],double *out);
int32_t vmar_geo_c_abi(void);
vmar_geo_status vmar_geo_c_sizes(int32_t op,size_t sizes[3]);
vmar_geo_status vmar_geo_c_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc);
void vmar_geo_c_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status);
#ifdef __cplusplus
}
#endif
#endif

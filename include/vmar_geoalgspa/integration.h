#ifndef VMAR_GEO_INTEGRATION_H
#define VMAR_GEO_INTEGRATION_H
#include "geoalgspa.h"
#ifdef __cplusplus
extern "C" {
#endif
/* E: ordered T_AB T_BC ... ; n=1..16, caller owns buffers. Right perturbations
 * of each factor in its source frame, dp in the final source frame. */
vmar_geo_status vmar_geo_chain_compose(const vmar_geo_se3 *poses,size_t n,vmar_geo_se3 *out);
/* directions: k rows of (6*n+3) doubles; k=1..16. Output y, then k dy. */
vmar_geo_status vmar_geo_chain_tangents(const vmar_geo_se3 *poses,size_t n,const double p[3],size_t k,const double *directions,size_t dc,double *out,size_t oc);
/* Jacobian of point action wrt right perturbations; 3 rows, 6*n columns. */
vmar_geo_status vmar_geo_chain_jacobian(const vmar_geo_se3 *poses,size_t n,const double p[3],double *out,size_t oc);
/* [V_A(6),F_A(6),I_A(36),h_A(6),power,energy], operands in last source frame. */
vmar_geo_status vmar_geo_chain_spatial(const vmar_geo_se3 *poses,size_t n,const double v[6],const double f[6],const double inertia[36],double out[56]);
/* Fixed segment in destination frame. [y(3),q(3),t, squared_distance,
 * Jq(3*6*n), gradient(6*n)]. Segment kink rejected. */
vmar_geo_status vmar_geo_chain_proximity(const vmar_geo_se3 *poses,size_t n,const double p[3],const double a[3],const double b[3],double *out,size_t oc);
uint32_t vmar_geo_e_abi(void);
vmar_geo_status vmar_geo_e_sizes(int32_t op,size_t counts[3]);
vmar_geo_status vmar_geo_e_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc);
void vmar_geo_e_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status);
#ifdef __cplusplus
}
#endif
#endif

#ifndef VMAR_GEO_GEOMETRY_H
#define VMAR_GEO_GEOMETRY_H
#include "geoalgspa.h"
#ifdef __cplusplus
extern "C" {
#endif
/* D candidate: common Cartesian frame; finite binary64, row-major.
 * Codes are geometric outcomes, not error statuses. No writes on error. */
typedef enum { VMAR_GEO_D_UNIQUE=1, VMAR_GEO_D_PARALLEL=2,
 VMAR_GEO_D_COINCIDENT=3, VMAR_GEO_D_DISJOINT=4, VMAR_GEO_D_OVERLAP=5,
 VMAR_GEO_D_DEGENERATE=6, VMAR_GEO_D_INDETERMINATE=7 } vmar_geo_relation;
/* dimension 2 or 3, kind 1 line (origin,direction), 2 segment (a,b),
 * 3 hyperplane (origin,normal). result=[q(n),parameter,distance]. */
vmar_geo_status vmar_geo_projection(size_t n,int kind,const double *x,const double *a,const double *b,double *out);
/* closest lines: [relation,qA(n),qB(n),distance]; directions not endpoints. */
vmar_geo_status vmar_geo_lines(size_t n,const double *a,const double *u,const double *b,const double *v,double *out);
/* [relation,p(2),q(2)] for intersection/overlap of closed 2D segments. */
vmar_geo_status vmar_geo_segments2(const double a[2],const double b[2],const double c[2],const double d[2],double out[5]);
/* [relation,p(3)] and [relation,p(3),unit direction(3)] respectively. */
vmar_geo_status vmar_geo_line_plane(const double a[3],const double d[3],const double p[3],const double n[3],double out[4]);
vmar_geo_status vmar_geo_planes(const double a[3],const double n[3],const double b[3],const double m[3],double out[7]);
/* Packed groups as B. t in [0,1], principal log, compatible frames. */
vmar_geo_status vmar_geo_interpolate(vmar_geo_group group,const double *a,const double *b,double t,double *out);
/* Derivative w.r.t. query point alone, row-major n*n; kink rejected. */
vmar_geo_status vmar_geo_projection_jacobian(size_t n,int kind,const double *x,const double *a,const double *b,double *out);
/* Point action Jacobian [rotation,translation], right=0 left; 3x6. */
vmar_geo_status vmar_geo_point_jacobian(const vmar_geo_se3 *t,const double p[3],int right,double out[18]);
/* k=1..16; directions k rows of [w(3),v(3),dp(3)].
 * out=[y(3),dy1(3),...,dyk(3)]; capacity in doubles, caller owns buffers. */
vmar_geo_status vmar_geo_point_tangents(const vmar_geo_se3 *t,const double p[3],int right,size_t k,const double *directions,double *out,size_t oc);
/* Closest pair of closed segments (including point segments); [class,qA,qB,distance]. */
vmar_geo_status vmar_geo_segment_pair(size_t n,const double *a,const double *b,const double *c,const double *d,double *out);
/* |sin(angle)| and rank class: 0 exact parallel,1 near parallel,2 regular. */
vmar_geo_status vmar_geo_line_condition(size_t n,const double *u,const double *v,double out[2]);
/* Quaternion orientation interpolation, canonical output (not raw component interpolation). */
vmar_geo_status vmar_geo_quat_interpolate(const vmar_geo_quat *a,const vmar_geo_quat *b,double t,vmar_geo_quat *out);
uint32_t vmar_geo_d_abi(void);
vmar_geo_status vmar_geo_d_sizes(int32_t op,size_t counts[3]);
vmar_geo_status vmar_geo_d_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc);
void vmar_geo_d_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status);
#ifdef __cplusplus
}
#endif
#endif

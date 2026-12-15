#ifndef VMAR_GEO_INTERNAL_H
#define VMAR_GEO_INTERNAL_H
#include <vmar_geoalgspa/geoalgspa.h>
#include <vmar_numalg/numalg.h>
#include <vmar_numalg/dynamics.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include <stddef.h>

#define GTRY(x) do { vmar_geo_status s_=(x); if(s_!=VMAR_GEO_OK) return s_; } while(0)
static inline vmar_geo_status geo_na_status(vmar_na_status s){
    switch(s){
    case VMAR_NA_OK:return VMAR_GEO_OK;
    case VMAR_NA_ERR_RANGE:return VMAR_GEO_ERR_RANGE;
    case VMAR_NA_ERR_ENV:return VMAR_GEO_ERR_ENV;
    case VMAR_NA_ERR_NONFINITE:return VMAR_GEO_ERR_NONFINITE;
    default:return VMAR_GEO_ERR_NUMALG;
    }
}
#define NTRY(x) GTRY(geo_na_status((x)))
static inline int finite_arr(const double *p,size_t n){
    for(size_t i=0;i<n;i++) if(!isfinite(p[i])) return 0;
    return 1;
}
static inline vmar_na_mat nm(const double *a,size_t m,size_t n){return (vmar_na_mat){a,m,n,n,1,m*n};}
static inline vmar_na_mat_mut nmm(double *a,size_t m,size_t n){return (vmar_na_mat_mut){a,m,n,n,1,m*n};}
static inline vmar_na_vec nv(const double *a,size_t n){return (vmar_na_vec){a,n,1,n};}
static inline vmar_na_vec_mut nvm(double *a,size_t n){return (vmar_na_vec_mut){a,n,1,n};}
static inline vmar_geo_status geo_dot(const double *a,const double *b,size_t n,double *out){
    return geo_na_status(vmar_na_dot(nv(a,n),nv(b,n),out));
}
static inline vmar_geo_status length(const double *a,size_t n,double *out){
    return geo_na_status(vmar_na_norm_l2(nv(a,n),out));
}
/* Dimensions are internal, n=2 or 3; distinct outputs and workspace. */
static inline vmar_geo_status geo_mm(const double *a,const double *b,size_t n,double *c){
    double ws[9]; return geo_na_status(vmar_na_gemm(nm(a,n,n),nm(b,n,n),nmm(c,n,n),(vmar_na_workspace){ws,9}));
}
static inline vmar_geo_status geo_mv(const double *a,const double *b,size_t n,double *c){
    double ws[3];return geo_na_status(vmar_na_gemv(nm(a,n,n),nv(b,n),nvm(c,n),(vmar_na_workspace){ws,3}));
}
static inline vmar_geo_status geo_transpose(const double *a,size_t n,double *out){
    double ws[9];return geo_na_status(vmar_na_transpose(nm(a,n,n),nmm(out,n,n),(vmar_na_workspace){ws,9}));
}
static inline vmar_geo_status geo_outer(const double *a,const double *b,size_t n,double *out){
    double ws[9];return geo_na_status(vmar_na_outer(nv(a,n),nv(b,n),nmm(out,n,n),(vmar_na_workspace){ws,9}));
}
static inline vmar_geo_status mm3(const double *a,const double *b,double *c){return geo_mm(a,b,3,c);}
static inline vmar_geo_status mv3(const double *a,const double *b,double *c){return geo_mv(a,b,3,c);}
/* Reuse NumAlg's binary64 environment check for pure sign/permutation primitives. */
static inline vmar_geo_status geo_env(void){const double one=1.;double out;return geo_dot(&one,&one,1,&out);}
static inline double geo_maxabs(const double *a,size_t n){double s=0.;for(size_t i=0;i<n;i++)s=fmax(s,fabs(a[i]));return s;}
#endif

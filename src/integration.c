#include "geo_internal.h"
#include <vmar_geoalgspa/spatial.h>
#include <vmar_geoalgspa/integration.h>
#define E_MAX 16u
/* prefix[i] = T0 ... Ti. Validate all poses, including n=1. */
static vmar_geo_status prefixes(const vmar_geo_se3 *p,size_t n,vmar_geo_se3 *prefix){
 if(!p||!prefix||n<1||n>E_MAX)return VMAR_GEO_ERR_ARGUMENT;
 vmar_geo_se3 id;GTRY(vmar_geo_se3_identity(p[0].to_frame,&id));
 GTRY(vmar_geo_se3_compose(&id,p,&prefix[0]));
 for(size_t i=1;i<n;i++)GTRY(vmar_geo_se3_compose(&prefix[i-1],&p[i],&prefix[i]));
 return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_chain_compose(const vmar_geo_se3 *p,size_t n,vmar_geo_se3 *out){
 if(!out)return VMAR_GEO_ERR_ARGUMENT;vmar_geo_se3 pre[E_MAX];GTRY(prefixes(p,n,pre));*out=pre[n-1];return VMAR_GEO_OK;
}
/* Right perturbation of factor i becomes left perturbation of total via Ad(prefix[i]). */
vmar_geo_status vmar_geo_chain_tangents(const vmar_geo_se3 *p,size_t n,const double x[3],size_t k,const double *d,size_t dc,double *out,size_t oc){
 if(!p||!x||!d||!out||n<1||n>E_MAX||k<1||k>E_MAX)return VMAR_GEO_ERR_ARGUMENT;
 size_t w=6*n+3;if(dc!=k*w||oc<3*(k+1))return VMAR_GEO_ERR_CAPACITY;
 if(!finite_arr(d,dc)||!finite_arr(x,3))return VMAR_GEO_ERR_NONFINITE;
 vmar_geo_se3 pre[E_MAX];GTRY(prefixes(p,n,pre));double ad[E_MAX][36],dirs[E_MAX*9]={0},z[51];
 for(size_t i=0;i<n;i++)GTRY(vmar_geo_se3_adjoint(&pre[i],ad[i]));
 for(size_t j=0;j<k;j++){
  for(size_t r=0;r<6;r++){double lhs[96],rhs[96];for(size_t i=0;i<n;i++)for(size_t c=0;c<6;c++){lhs[6*i+c]=ad[i][6*r+c];rhs[6*i+c]=d[j*w+6*i+c];}GTRY(geo_dot(lhs,rhs,6*n,&dirs[j*9+r]));}
  memcpy(dirs+j*9+6,d+j*w+6*n,3*sizeof(double));
 }
 GTRY(vmar_geo_point_tangents(&pre[n-1],x,0,k,dirs,z,51));memcpy(out,z,3*(k+1)*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_chain_jacobian(const vmar_geo_se3 *p,size_t n,const double x[3],double *out,size_t oc){
 if(!p||!x||!out||n<1||n>E_MAX)return VMAR_GEO_ERR_ARGUMENT;
 if(oc<18*n)return VMAR_GEO_ERR_CAPACITY;
 vmar_geo_se3 pre[E_MAX];double j[18],ad[36],z[288],block[18],ws[18];GTRY(prefixes(p,n,pre));GTRY(vmar_geo_point_jacobian(&pre[n-1],x,0,j));
 for(size_t i=0;i<n;i++){GTRY(vmar_geo_se3_adjoint(&pre[i],ad));NTRY(vmar_na_gemm(nm(j,3,6),nm(ad,6,6),nmm(block,3,6),(vmar_na_workspace){ws,18}));for(size_t r=0;r<3;r++)memcpy(z+r*6*n+6*i,block+6*r,6*sizeof(double));}
 memcpy(out,z,18*n*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_chain_spatial(const vmar_geo_se3 *p,size_t n,const double v[6],const double f[6],const double I[36],double out[56]){
 if(!v||!f||!I||!out)return VMAR_GEO_ERR_ARGUMENT;
 vmar_geo_se3 t;double z[56];GTRY(vmar_geo_chain_compose(p,n,&t));GTRY(vmar_geo_spatial_motion(&t,v,z));GTRY(vmar_geo_spatial_force(&t,f,z+6));GTRY(vmar_geo_spatial_inertia_reframe(&t,I,z+12));GTRY(vmar_geo_spatial_momentum(z+12,z,z+48));GTRY(vmar_geo_spatial_power(z,z+6,z+54));GTRY(vmar_geo_spatial_energy(z+12,z,z+55));memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_chain_proximity(const vmar_geo_se3 *p,size_t n,const double x[3],const double a[3],const double b[3],double *out,size_t oc){
 if(!p||!x||!a||!b||!out||n<1||n>E_MAX)return VMAR_GEO_ERR_ARGUMENT;
 if(oc<8+24*n)return VMAR_GEO_ERR_CAPACITY;
 vmar_geo_se3 t;double z[392],q[5],P[9],J[288],ws[288],delta[3];size_t w=6*n;
 GTRY(vmar_geo_chain_compose(p,n,&t));GTRY(vmar_geo_se3_apply(&t,x,z));GTRY(vmar_geo_projection(3,2,z,a,b,q));GTRY(vmar_geo_projection_jacobian(3,2,z,a,b,P));GTRY(vmar_geo_chain_jacobian(p,n,x,J,288));
 memcpy(z+3,q,4*sizeof(double));for(size_t r=0;r<3;r++)delta[r]=z[r]-q[r];GTRY(geo_dot(delta,delta,3,z+7));
 NTRY(vmar_na_gemm(nm(P,3,3),nm(J,3,w),nmm(z+8,3,w),(vmar_na_workspace){ws,288}));
 for(size_t c=0;c<w;c++){double v[3];for(size_t r=0;r<3;r++)v[r]=J[r*w+c]-z[8+r*w+c];double dot;GTRY(geo_dot(delta,v,3,&dot));z[8+3*w+c]=2*dot;}
 if(!finite_arr(z,8+4*w))return VMAR_GEO_ERR_RANGE;
 memcpy(out,z,(8+4*w)*sizeof(double));return VMAR_GEO_OK;
}

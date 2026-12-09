#include "geo_internal.h"
#include <vmar_geoalgspa/geometry.h>
#include <vmar_numalg/differential.h>
#define MAXK 16
vmar_geo_status vmar_geo_point_tangents(const vmar_geo_se3 *t,const double p[3],int right,size_t k,const double *dirs,double *out,size_t oc){
 if(!t||!p||!dirs||!out||(right!=0&&right!=1)||k<1||k>MAXK)return VMAR_GEO_ERR_ARGUMENT;
 if(oc<3*(k+1))return VMAR_GEO_ERR_CAPACITY;
 if(!finite_arr(dirs,9*k))return VMAR_GEO_ERR_NONFINITE;
 double y[3];GTRY(vmar_geo_se3_apply(t,p,y)); /* validate pose, p and environment */
 double a[12*(MAXK+1)]={0},b[4*(MAXK+1)]={0},z[3*(MAXK+1)],work[3*(MAXK+1)];
 const double *R=t->rotation.data,*q=t->translation;
 for(int i=0;i<3;i++){for(int j=0;j<3;j++)a[4*i+j]=R[3*i+j];a[4*i+3]=q[i];b[i]=p[i];}b[3]=1.;
 for(size_t h=0;h<k;h++){
  const double *d=dirs+9*h;double K[9],dR[9],dt[3];GTRY(vmar_geo_skew3(d,K));
  if(right){GTRY(mm3(R,K,dR));GTRY(mv3(R,d+3,dt));}
  else {GTRY(mm3(K,R,dR));GTRY(mv3(K,q,dt));for(int i=0;i<3;i++)dt[i]+=d[i+3];}
  if(!finite_arr(dt,3))return VMAR_GEO_ERR_RANGE;
  for(int i=0;i<3;i++){for(int j=0;j<3;j++)a[12*(h+1)+4*i+j]=dR[3*i+j];a[12*(h+1)+4*i+3]=dt[i];b[4*(h+1)+i]=d[6+i];}
 }
 int32_t req[6]={VMAR_AD_GEMM_BLOCK,3,4,1,0,(int32_t)k};size_t sz[5];NTRY(vmar_na_ad_layout(req,sz));
 if(sz[0]!=12*(k+1)||sz[1]!=4*(k+1)||sz[2]!=3*(k+1)||sz[3]>sizeof(work)/sizeof(*work)||sz[4])return VMAR_GEO_ERR_NUMALG;
 NTRY(vmar_na_ad_run(req,a,sz[0],b,sz[1],z,sz[2],(vmar_na_work){{work,sz[3]},NULL,0}));
 memcpy(out,z,sz[2]*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_point_jacobian(const vmar_geo_se3 *t,const double p[3],int right,double out[18]){
 if(!out)return VMAR_GEO_ERR_ARGUMENT;double d[54]={0},z[21],j[18];for(int i=0;i<6;i++)d[9*i+i]=1.;
 GTRY(vmar_geo_point_tangents(t,p,right,6,d,z,21));for(int i=0;i<3;i++)for(int k=0;k<6;k++)j[6*i+k]=z[3*(k+1)+i];memcpy(out,j,sizeof j);return VMAR_GEO_OK;
}

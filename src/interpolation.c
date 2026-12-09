#include "geo_internal.h"
#include <vmar_geoalgspa/geometry.h>
vmar_geo_status vmar_geo_interpolate(vmar_geo_group g,const double *a,const double *b,double t,double *out){
 if(!a||!b||!out||g<VMAR_GEO_SO2||g>VMAR_GEO_SE3)return VMAR_GEO_ERR_ARGUMENT;
 if(!isfinite(t))return VMAR_GEO_ERR_NONFINITE;if(t<0||t>1)return VMAR_GEO_ERR_GEOMETRY;
 double z[14],xi[6],inv[14],rel[14],inc[14];size_t n=0,k=0;
 if(g==VMAR_GEO_SO2){vmar_geo_so2 p={a[0],a[1]},q={b[0],b[1]},r,s;GTRY(vmar_geo_so2_inverse(&p,&r));GTRY(vmar_geo_so2_compose(&r,&q,&s));GTRY(vmar_geo_so2_to_angle(&s,xi));GTRY(vmar_geo_so2_from_angle(t*xi[0],&r));GTRY(vmar_geo_so2_compose(&p,&r,&s));z[0]=s.c;z[1]=s.s;n=2;}
 else if(g==VMAR_GEO_SO3){vmar_geo_so3 p,q,r,s;memcpy(p.data,a,sizeof p.data);memcpy(q.data,b,sizeof q.data);GTRY(vmar_geo_so3_inverse(&p,&r));GTRY(vmar_geo_so3_compose(&r,&q,&s));GTRY(vmar_geo_so3_log(&s,xi));for(int i=0;i<3;i++)xi[i]*=t;GTRY(vmar_geo_so3_exp(xi,&r));GTRY(vmar_geo_so3_compose(&p,&r,&s));memcpy(z,s.data,sizeof s.data);n=9;}
 else {int i,c,l,e;if(g==VMAR_GEO_SE2){n=6;k=3;i=VMAR_GEO_B_SE2_INVERSE;c=VMAR_GEO_B_SE2_COMPOSE;l=VMAR_GEO_B_SE2_LOG;e=VMAR_GEO_B_SE2_EXP;}else{n=14;k=6;i=VMAR_GEO_B_SE3_INVERSE;c=VMAR_GEO_B_SE3_COMPOSE;l=VMAR_GEO_B_SE3_LOG;e=VMAR_GEO_B_SE3_EXP;}
  if(a[n-2]!=b[n-2]||a[n-1]!=b[n-1])return VMAR_GEO_ERR_FRAME;
  GTRY(vmar_geo_b_eval(i,a,n,NULL,0,inv,n));GTRY(vmar_geo_b_eval(c,inv,n,b,n,rel,n));GTRY(vmar_geo_b_eval(l,rel,n,NULL,0,xi,k));for(size_t j=0;j<k;j++)xi[j]*=t;
  double f[2]={a[n-1],a[n-1]};GTRY(vmar_geo_b_eval(e,xi,k,f,2,inc,n));GTRY(vmar_geo_b_eval(c,a,n,inc,n,z,n));
 }
 /* Validate both endpoints before returning bitwise endpoint. */
 memcpy(out,t==0?a:t==1?b:z,n*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_quat_interpolate(const vmar_geo_quat *a,const vmar_geo_quat *b,double t,vmar_geo_quat *out){
 if(!a||!b||!out)return VMAR_GEO_ERR_ARGUMENT;vmar_geo_so3 p,q,r;vmar_geo_quat z;
 GTRY(vmar_geo_quat_to_so3(a,&p));GTRY(vmar_geo_quat_to_so3(b,&q));GTRY(vmar_geo_interpolate(VMAR_GEO_SO3,p.data,q.data,t,r.data));GTRY(vmar_geo_so3_to_quat(&r,&z));*out=z;return VMAR_GEO_OK;
}

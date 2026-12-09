#include "geo_internal.h"
#include <vmar_geoalgspa/geometry.h>
#define EPS 1e-12
static vmar_geo_status inputs(size_t n,const double *a,const double *b,const double *c){
 if((n!=2&&n!=3)||!a||!b||!c)return VMAR_GEO_ERR_ARGUMENT;
 if(!finite_arr(a,n)||!finite_arr(b,n)||!finite_arr(c,n))return VMAR_GEO_ERR_NONFINITE;
 return geo_env();
}
static vmar_geo_status diff(size_t n,const double *a,const double *b,double *z){for(size_t i=0;i<n;i++)z[i]=a[i]-b[i];return finite_arr(z,n)?VMAR_GEO_OK:VMAR_GEO_ERR_RANGE;}
static vmar_geo_status unit(size_t n,const double *a,double *u){return n==2?vmar_geo_vec2_unit(a,u):vmar_geo_vec3_unit(a,u);}
static vmar_geo_status point(size_t n,const double *a,const double *u,double s,double *z){for(size_t i=0;i<n;i++)z[i]=fma(s,u[i],a[i]);return finite_arr(z,n)?VMAR_GEO_OK:VMAR_GEO_ERR_RANGE;}
static vmar_geo_status parameter(size_t n,const double *d,const double *u,double s,double *t){double scale=geo_maxabs(d,n),ds[3],q; if(scale==0)return VMAR_GEO_ERR_GEOMETRY;for(size_t i=0;i<n;i++)ds[i]=d[i]/scale;GTRY(geo_dot(ds,u,n,&q));*t=(s/scale)/q;return isfinite(*t)?VMAR_GEO_OK:VMAR_GEO_ERR_RANGE;}
static vmar_geo_status projection(size_t n,int kind,const double *x,const double *a,const double *b,double *z,double *u,int *active){
 GTRY(inputs(n,x,a,b));if(kind<1||kind>3)return VMAR_GEO_ERR_ARGUMENT;
 double d[3],r[3],s,t;
 if(kind==2){GTRY(diff(n,b,a,d));}else memcpy(d,b,n*sizeof(double));
 GTRY(diff(n,x,a,r));
 if(kind==2&&geo_maxabs(d,n)==0){memcpy(z,a,n*sizeof(double));z[n]=0;GTRY(length(r,n,z+n+1));*active=0;return VMAR_GEO_OK;}
 GTRY(unit(n,d,u));GTRY(geo_dot(r,u,n,&s));GTRY(parameter(n,d,u,s,&t));
 *active=1;
 if(kind==2&&t<=0){memcpy(z,a,n*sizeof(double));*active=t==0?-1:0;t=0;}
 else if(kind==2&&t>=1){memcpy(z,b,n*sizeof(double));*active=t==1?-1:0;t=1;}
 else if(kind==3){GTRY(point(n,x,u,-s,z));}
 else {GTRY(point(n,a,u,s,z));}
 GTRY(diff(n,x,z,r));GTRY(length(r,n,z+n+1));z[n]=t;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_projection(size_t n,int kind,const double *x,const double *a,const double *b,double *out){double z[5],u[3];int active;if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(projection(n,kind,x,a,b,z,u,&active));memcpy(out,z,(n+2)*sizeof(double));return VMAR_GEO_OK;}
vmar_geo_status vmar_geo_projection_jacobian(size_t n,int kind,const double *x,const double *a,const double *b,double *out){double z[5],u[3],j[9]={0};int active;if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(projection(n,kind,x,a,b,z,u,&active));if(active<0)return VMAR_GEO_ERR_GEOMETRY;if(active){GTRY(geo_outer(u,u,n,j));if(kind==3)for(size_t i=0;i<n;i++)for(size_t k=0;k<n;k++)j[i*n+k]=(i==k?1.:0.)-j[i*n+k];}memcpy(out,j,n*n*sizeof(double));return VMAR_GEO_OK;}
/* Distances and classifications in a translated local frame. Approximate
 * coincidence band uses EPS*max(1,|b-a|); near angular rank loss is explicit. */
vmar_geo_status vmar_geo_lines(size_t n,const double *a,const double *u,const double *b,const double *v,double *out){
 double U[3],V[3],r[3],z[8]={0},w[3]={0},h,ru,scale,sep,sa,sb,dot;
 if(!out||!v)return VMAR_GEO_ERR_ARGUMENT;GTRY(inputs(n,a,u,b));if(!finite_arr(v,n))return VMAR_GEO_ERR_NONFINITE;
 if(geo_maxabs(u,n)==0||geo_maxabs(v,n)==0){z[0]=VMAR_GEO_D_DEGENERATE;goto done;}
 GTRY(unit(n,u,U));GTRY(unit(n,v,V));GTRY(diff(n,b,a,r));GTRY(length(r,n,&scale));scale=fmax(1.,scale);
 if(n==2){GTRY(vmar_geo_vec2_wedge(U,V,&h));h=fabs(h);}else{GTRY(vmar_geo_vec3_cross(U,V,w));GTRY(length(w,3,&h));}
 GTRY(geo_dot(r,U,n,&ru));
 if(h<=EPS){
  if(h!=0){z[0]=VMAR_GEO_D_INDETERMINATE;goto done;}
  GTRY(point(n,a,U,ru,z+1));memcpy(z+1+n,b,n*sizeof(double));GTRY(diff(n,z+1,b,r));GTRY(length(r,n,&sep));z[0]=sep<=EPS*scale?VMAR_GEO_D_COINCIDENT:VMAR_GEO_D_PARALLEL;z[2*n+1]=sep;goto done;
 }
 if(n==2){double den,num;GTRY(vmar_geo_vec2_wedge(U,V,&den));GTRY(vmar_geo_vec2_wedge(r,V,&num));sa=num/den;GTRY(vmar_geo_vec2_wedge(r,U,&num));sb=num/den;}
 else { /* cross-product formula avoids loss in 1-dot^2 */
  double rw[3],vw[3];GTRY(vmar_geo_vec3_cross(r,V,rw));GTRY(vmar_geo_vec3_cross(r,U,vw));GTRY(geo_dot(rw,w,3,&dot));sa=dot/(h*h);GTRY(geo_dot(vw,w,3,&dot));sb=dot/(h*h);
 }
 GTRY(point(n,a,U,sa,z+1));GTRY(point(n,b,V,sb,z+1+n));GTRY(diff(n,z+1,z+1+n,r));GTRY(length(r,n,&sep));if(sep>EPS*scale&&n==2){memset(z,0,sizeof z);z[0]=VMAR_GEO_D_INDETERMINATE;}else{z[0]=sep<=EPS*scale?VMAR_GEO_D_UNIQUE:VMAR_GEO_D_DISJOINT;z[2*n+1]=sep;}
 done: memcpy(out,z,(2*n+2)*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_segments2(const double a[2],const double b[2],const double c[2],const double d[2],double out[5]){
 double u[2],v[2],r[2],z[5]={0},l[6],U[2],t,s,den,lo,hi,proj[4];
 if(!out||!d)return VMAR_GEO_ERR_ARGUMENT;GTRY(inputs(2,a,b,c));if(!finite_arr(d,2))return VMAR_GEO_ERR_NONFINITE;
 GTRY(diff(2,b,a,u));GTRY(diff(2,d,c,v));
 if(geo_maxabs(u,2)==0||geo_maxabs(v,2)==0){z[0]=VMAR_GEO_D_DEGENERATE;goto done;}
 GTRY(vmar_geo_lines(2,a,u,c,v,l));
 if(l[0]==VMAR_GEO_D_UNIQUE){GTRY(vmar_geo_projection(2,1,l+1,a,u,proj));t=proj[2];GTRY(vmar_geo_projection(2,1,l+3,c,v,proj));s=proj[2];if(t>=-EPS&&t<=1+EPS&&s>=-EPS&&s<=1+EPS){z[0]=VMAR_GEO_D_UNIQUE;memcpy(z+1,l+1,2*sizeof(double));memcpy(z+3,l+1,2*sizeof(double));}else z[0]=VMAR_GEO_D_DISJOINT;}
 else if(l[0]==VMAR_GEO_D_COINCIDENT){GTRY(unit(2,u,U));GTRY(diff(2,c,a,r));GTRY(geo_dot(r,U,2,&s));GTRY(parameter(2,u,U,s,&t));GTRY(diff(2,d,a,r));GTRY(geo_dot(r,U,2,&s));GTRY(parameter(2,u,U,s,&den));lo=fmax(0.,fmin(t,den));hi=fmin(1.,fmax(t,den));if(lo>hi+EPS)z[0]=VMAR_GEO_D_DISJOINT;else{lo=fmin(1.,fmax(0.,lo));hi=fmin(1.,fmax(lo,hi));z[0]=hi-lo<=EPS?VMAR_GEO_D_UNIQUE:VMAR_GEO_D_OVERLAP;GTRY(point(2,a,u,lo,z+1));GTRY(point(2,a,u,z[0]==VMAR_GEO_D_UNIQUE?lo:hi,z+3));}}
 else z[0]=l[0]==VMAR_GEO_D_PARALLEL?VMAR_GEO_D_DISJOINT:l[0];
 done:memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_line_plane(const double a[3],const double d[3],const double p[3],const double n[3],double out[4]){
 double U[3],N[3],r[3],z[4]={0},den,num,scale;if(!out||!n)return VMAR_GEO_ERR_ARGUMENT;GTRY(inputs(3,a,d,p));if(!finite_arr(n,3))return VMAR_GEO_ERR_NONFINITE;
 if(geo_maxabs(d,3)==0||geo_maxabs(n,3)==0){z[0]=VMAR_GEO_D_DEGENERATE;goto done;}
 GTRY(unit(3,d,U));GTRY(unit(3,n,N));GTRY(diff(3,p,a,r));GTRY(length(r,3,&scale));GTRY(geo_dot(N,U,3,&den));GTRY(geo_dot(N,r,3,&num));
 if(fabs(den)<=EPS){z[0]=den!=0?VMAR_GEO_D_INDETERMINATE:fabs(num)<=EPS*fmax(1.,scale)?VMAR_GEO_D_COINCIDENT:VMAR_GEO_D_PARALLEL;}else{z[0]=VMAR_GEO_D_UNIQUE;GTRY(point(3,a,U,num/den,z+1));}
 done:memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_planes(const double a[3],const double n[3],const double b[3],const double m[3],double out[7]){
 double N[3],M[3],w[3],v[3],r[3],z[7]={0},h,s,den,scale;if(!out||!m)return VMAR_GEO_ERR_ARGUMENT;GTRY(inputs(3,a,n,b));if(!finite_arr(m,3))return VMAR_GEO_ERR_NONFINITE;
 if(geo_maxabs(n,3)==0||geo_maxabs(m,3)==0){z[0]=VMAR_GEO_D_DEGENERATE;goto done;}
 GTRY(unit(3,n,N));GTRY(unit(3,m,M));GTRY(diff(3,b,a,r));GTRY(vmar_geo_vec3_cross(N,M,w));GTRY(length(w,3,&h));GTRY(geo_dot(M,r,3,&s));GTRY(length(r,3,&scale));
 if(h<=EPS){z[0]=h!=0?VMAR_GEO_D_INDETERMINATE:fabs(s)<=EPS*fmax(1.,scale)?VMAR_GEO_D_COINCIDENT:VMAR_GEO_D_PARALLEL;}
 else{GTRY(unit(3,w,z+4));GTRY(vmar_geo_vec3_cross(z+4,N,v));GTRY(geo_dot(M,v,3,&den));z[0]=VMAR_GEO_D_UNIQUE;GTRY(point(3,a,v,s/den,z+1));}
 done:memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
/* Closed segments: nearest pair. Endpoints projected on other segment plus
 * unconstrained closest pair of supporting lines if inside both segments. */
vmar_geo_status vmar_geo_segment_pair(size_t n,const double *a,const double *b,const double *c,const double *d,double *out){
 double u[3],v[3],z[8]={0},p[5],q[5],l[8],r[3],best=INFINITY,scale;
 if(!out||!d)return VMAR_GEO_ERR_ARGUMENT;GTRY(inputs(n,a,b,c));if(!finite_arr(d,n))return VMAR_GEO_ERR_NONFINITE;
 GTRY(diff(n,b,a,u));GTRY(diff(n,d,c,v));GTRY(diff(n,c,a,r));GTRY(length(r,n,&scale));scale=fmax(1.,scale);
 int deg=geo_maxabs(u,n)==0||geo_maxabs(v,n)==0;
 for(int i=0;i<4;i++){const double *x=i==0?a:i==1?b:i==2?c:d;
  GTRY(vmar_geo_projection(n,2,x,i<2?c:a,i<2?d:b,p));
  if(p[n+1]<best){best=p[n+1];memcpy(z+1,i<2?x:p,n*sizeof(double));memcpy(z+1+n,i<2?p:x,n*sizeof(double));}}
 int overlap=0,uncertain=0;
 if(!deg){GTRY(vmar_geo_lines(n,a,u,c,v,l));
  if(l[0]==VMAR_GEO_D_UNIQUE||l[0]==VMAR_GEO_D_DISJOINT){GTRY(vmar_geo_projection(n,1,l+1,a,u,p));GTRY(vmar_geo_projection(n,1,l+1+n,c,v,q));if(p[n]>=0&&p[n]<=1&&q[n]>=0&&q[n]<=1&&l[2*n+1]<best){best=l[2*n+1];memcpy(z+1,l+1,2*n*sizeof(double));}}
  else if(l[0]==VMAR_GEO_D_COINCIDENT){GTRY(vmar_geo_projection(n,1,c,a,u,p));GTRY(vmar_geo_projection(n,1,d,a,u,q));double lo=fmax(0.,fmin(p[n],q[n])),hi=fmin(1.,fmax(p[n],q[n]));overlap=hi-lo>EPS;}
  else if(l[0]==VMAR_GEO_D_INDETERMINATE)uncertain=1;
 }
 if(uncertain){memset(z,0,sizeof z);z[0]=VMAR_GEO_D_INDETERMINATE;}
 else {z[0]=deg?VMAR_GEO_D_DEGENERATE:overlap?VMAR_GEO_D_OVERLAP:best<=EPS*scale?VMAR_GEO_D_UNIQUE:VMAR_GEO_D_DISJOINT;z[2*n+1]=best;}
 memcpy(out,z,(2*n+2)*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_line_condition(size_t n,const double *u,const double *v,double out[2]){
 double U[3],V[3],w[3],h,z[2];if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(inputs(n,u,v,u));GTRY(unit(n,u,U));GTRY(unit(n,v,V));
 if(n==2){GTRY(vmar_geo_vec2_wedge(U,V,&h));h=fabs(h);}else{GTRY(vmar_geo_vec3_cross(U,V,w));GTRY(length(w,3,&h));}
 z[0]=fmin(1.,h);z[1]=h==0?0:h<=EPS?1:2;memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}

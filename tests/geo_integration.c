#include <vmar_geoalgspa/integration.h>
#include <vmar_geoalgspa/spatial.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define T(e) do{if(!(e)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#e);return 1;}++checks;}while(0)
#define OK(e) T((e)==VMAR_GEO_OK)
int main(void){int checks=0;vmar_geo_se3 p[3],t;double x[3]={1,2,3},y[3],J[54],d[336]={0},z[80],I[36];
 for(size_t i=0;i<3;i++)OK(vmar_geo_se3_exp((double[]){.1,.2,-.1,1.,0.,0.},(uint32_t)i+1,(uint32_t)i+2,p+i));
 OK(vmar_geo_chain_compose(p,3,&t));T(t.to_frame==1&&t.from_frame==4);OK(vmar_geo_se3_apply(&t,x,y));
 OK(vmar_geo_chain_jacobian(p,3,x,J,54));for(size_t i=0;i<16;i++)d[i*21+i]=1;
 OK(vmar_geo_chain_tangents(p,3,x,16,d,336,z,80));for(size_t r=0;r<3;r++){T(fabs(z[r]-y[r])<1e-12);for(size_t i=0;i<16;i++)T(fabs(z[3+3*i+r]-J[r*18+i])<1e-12);}
 OK(vmar_geo_spatial_inertia(2,(double[]){.1,.2,.3},(double[]){1,0,0,0,1,0,0,0,1},I));
 OK(vmar_geo_chain_spatial(p,3,(double[]){1,2,3,4,5,6},(double[]){6,5,4,3,2,1},I,z));T(fabs(z[54]-56)<1e-10);T(fabs(z[55]-84)<1e-10);
 OK(vmar_geo_chain_proximity(p,3,x,(double[]){-100,0,0},(double[]){100,0,0},z,80));T(fabs(z[7]-(y[1]*y[1]+y[2]*y[2]))<1e-10);
 for(size_t i=0;i<80;i++){z[i]=123.;}T(vmar_geo_chain_jacobian(p,3,x,z,53)==VMAR_GEO_ERR_CAPACITY);for(size_t i=0;i<80;i++)T(z[i]==123.);
 p[1].to_frame=9;T(vmar_geo_chain_jacobian(p,3,x,z,80)==VMAR_GEO_ERR_FRAME);T(z[0]==123.);T(vmar_geo_chain_compose(p,0,&t)==VMAR_GEO_ERR_ARGUMENT);
 vmar_geo_se3 longp[16];double bigj[288],longd[16*99]={0},longz[392];
 for(size_t i=0;i<16;i++){OK(vmar_geo_se3_identity((uint32_t)i+1,longp+i));longp[i].from_frame=(uint32_t)i+2;longp[i].translation[0]=1;}
 OK(vmar_geo_chain_compose(longp,16,&t));T(t.translation[0]==16&&t.from_frame==17);
 OK(vmar_geo_chain_jacobian(longp,16,x,bigj,288));for(size_t i=0;i<16;i++)longd[i*99+6*i+3]=1;
 OK(vmar_geo_chain_tangents(longp,16,x,16,longd,16*99,longz,392));T(longz[0]==17);for(size_t i=0;i<16;i++){T(longz[3+3*i]==1);T(longz[4+3*i]==0);T(longz[5+3*i]==0);}
 OK(vmar_geo_chain_proximity(longp,16,x,(double[]){-100,0,0},(double[]){100,0,0},longz,392));T(fabs(longz[7]-13)<1e-12);
 T(vmar_geo_chain_tangents(longp,16,x,17,longd,16*99,longz,392)==VMAR_GEO_ERR_ARGUMENT);
 T(vmar_geo_chain_tangents(longp,16,x,16,longd,16*99-1,longz,392)==VMAR_GEO_ERR_CAPACITY);
 T(vmar_geo_chain_compose(longp,17,&t)==VMAR_GEO_ERR_ARGUMENT);
 longp[0].translation[0]=1e308;longp[1].translation[0]=1e308;double before=t.translation[0];T(vmar_geo_chain_compose(longp,2,&t)!=VMAR_GEO_OK);T(t.translation[0]==before);
 printf("GEO integration: %d checks PASS\n",checks);return 0;}

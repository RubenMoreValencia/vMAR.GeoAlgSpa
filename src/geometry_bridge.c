#include "geo_internal.h"
#include <vmar_geoalgspa/geometry.h>
#include <limits.h>
_Static_assert(sizeof(int)==sizeof(int32_t)&&INT_MAX==INT32_MAX,"R int32 required");
/* IDs deliberately independent from A,B,C. See API_MP_F3_D.md. */
static const size_t dims[][3]={
 {2,4,4},{3,6,5},{2,4,4},{3,6,5},{2,4,4},{3,6,5},
 {4,4,6},{6,6,8},{4,4,5},{6,6,4},{6,6,7},
 {2,3,2},{9,10,9},{6,7,6},{14,15,14},
 {2,4,4},{3,6,9},{2,4,4},{3,6,9},{2,4,4},{3,6,9},
 {18,0,18},{18,27,12},{18,54,21},{4,4,6},{6,6,8},{2,2,2},{3,3,2},{4,5,4}};
uint32_t vmar_geo_d_abi(void){return 10000u;}
vmar_geo_status vmar_geo_d_sizes(int32_t op,size_t z[3]){if(!z||op<1||(size_t)op>sizeof dims/sizeof dims[0])return VMAR_GEO_ERR_ARGUMENT;memcpy(z,dims[op-1],sizeof dims[0]);return VMAR_GEO_OK;}
static vmar_geo_status parse(const double *a,vmar_geo_se3 *t){for(int i=12;i<14;i++)if(a[i]<1||a[i]>UINT32_MAX||floor(a[i])!=a[i])return VMAR_GEO_ERR_FRAME;memcpy(t->rotation.data,a,9*sizeof(double));memcpy(t->translation,a+9,3*sizeof(double));t->to_frame=(uint32_t)a[12];t->from_frame=(uint32_t)a[13];return VMAR_GEO_OK;}
vmar_geo_status vmar_geo_d_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc){
 size_t n[3];GTRY(vmar_geo_d_sizes(op,n));if(ac!=n[0]||bc!=n[1]||oc<n[2])return VMAR_GEO_ERR_CAPACITY;if(!a||!out||(bc&&!b))return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(a,ac)||(bc&&!finite_arr(b,bc)))return VMAR_GEO_ERR_NONFINITE;double z[21];
 if(op<=6){GTRY(vmar_geo_projection(ac,(op+1)/2,a,b,b+ac,z));}
 else if(op==7||op==8){size_t d=ac/2;GTRY(vmar_geo_lines(d,a,a+d,b,b+d,z));}
 else if(op==9){GTRY(vmar_geo_segments2(a,a+2,b,b+2,z));}
 else if(op==10){GTRY(vmar_geo_line_plane(a,a+3,b,b+3,z));}
 else if(op==11){GTRY(vmar_geo_planes(a,a+3,b,b+3,z));}
 else if(op<=15){GTRY(vmar_geo_interpolate((vmar_geo_group)(op-11),a,b,b[ac],z));}
 else if(op<=21){GTRY(vmar_geo_projection_jacobian(ac,(op-14)/2,a,b,b+ac,z));}
 else if(op==25||op==26){size_t d=ac/2;GTRY(vmar_geo_segment_pair(d,a,a+d,b,b+d,z));}
 else if(op==27||op==28){GTRY(vmar_geo_line_condition(ac,a,b,z));}
 else if(op==29){vmar_geo_quat p={a[0],a[1],a[2],a[3]},q={b[0],b[1],b[2],b[3]},r;GTRY(vmar_geo_quat_interpolate(&p,&q,b[4],&r));z[0]=r.w;z[1]=r.x;z[2]=r.y;z[3]=r.z;}
 else {vmar_geo_se3 t;GTRY(parse(a,&t));if(a[17]!=0&&a[17]!=1)return VMAR_GEO_ERR_ARGUMENT;int right=(int)a[17];if(op==22){GTRY(vmar_geo_point_jacobian(&t,a+14,right,z));}else{GTRY(vmar_geo_point_tangents(&t,a+14,right,bc/9,b,z,21));}}
 memcpy(out,z,n[2]*sizeof(double));return VMAR_GEO_OK;
}
void vmar_geo_d_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status){if(!status)return;if(!op||!ac||!bc||!oc||*ac<0||*bc<0||*oc<0){*status=VMAR_GEO_ERR_ARGUMENT;return;}*status=vmar_geo_d_eval(*op,a,(size_t)*ac,b,(size_t)*bc,out,(size_t)*oc);}

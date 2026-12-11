#include "geo_internal.h"
#include <limits.h>
#include <vmar_geoalgspa/geoalgspa.h>
_Static_assert(sizeof(int)==sizeof(int32_t)&&INT_MAX==INT32_MAX,"R .C adapter requires 32-bit int");
static const size_t dims[][3]={{14,14,6},{6,1,36}};
uint32_t vmar_geo_f_abi(void){return 10000u;}
vmar_geo_status vmar_geo_f_sizes(int32_t op,size_t z[3]){
    if(!z||op<1||(size_t)op>sizeof dims/sizeof dims[0])return VMAR_GEO_ERR_ARGUMENT;
    memcpy(z,dims[op-1],sizeof dims[0]);return VMAR_GEO_OK;
}
static vmar_geo_status parse_pose(const double *a,vmar_geo_se3 *p){
    if(!a||!p)return VMAR_GEO_ERR_ARGUMENT;
    if(!isfinite(a[12])||!isfinite(a[13])||a[12]<1||a[13]<1||
       a[12]>UINT32_MAX||a[13]>UINT32_MAX||floor(a[12])!=a[12]||floor(a[13])!=a[13])return VMAR_GEO_ERR_FRAME;
    memcpy(p->rotation.data,a,9*sizeof(double));memcpy(p->translation,a+9,3*sizeof(double));
    p->to_frame=(uint32_t)a[12];p->from_frame=(uint32_t)a[13];return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_f_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc){
    size_t d[3];GTRY(vmar_geo_f_sizes(op,d));
    if(ac!=d[0]||bc!=d[1]||oc<d[2])return VMAR_GEO_ERR_CAPACITY;
    if(!a||!out||(bc&&!b))return VMAR_GEO_ERR_ARGUMENT;
    if(!finite_arr(a,ac)||(bc&&!finite_arr(b,bc)))return VMAR_GEO_ERR_NONFINITE;
    double z[36];vmar_geo_status s;
    if(op==1){vmar_geo_se3 r,t;s=parse_pose(a,&r);if(s)return s;s=parse_pose(b,&t);if(s)return s;s=vmar_geo_se3_pose_error(&r,&t,z);}
    else {if(b[0]!=0.0&&b[0]!=1.0)return VMAR_GEO_ERR_ARGUMENT;s=vmar_geo_se3_log_differential(a,(int)b[0],z);}
    if(s==VMAR_GEO_OK) memcpy(out,z,d[2]*sizeof(double));
    return s;
}
void vmar_geo_f_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status){
    if(!status)return;
    if(!op||!ac||!bc||!oc||*ac<0||*bc<0||*oc<0){*status=VMAR_GEO_ERR_ARGUMENT;return;}
    *status=vmar_geo_f_eval(*op,a,(size_t)*ac,b,(size_t)*bc,out,(size_t)*oc);
}

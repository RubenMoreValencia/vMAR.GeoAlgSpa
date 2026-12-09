#include "geo_internal.h"
#include <vmar_geoalgspa/integration.h>
#include <limits.h>
_Static_assert(sizeof(int)==sizeof(int32_t)&&INT_MAX==INT32_MAX,"R int32 required");
static const size_t dims[][3]={{42,0,14},{42,3,3},{42,3,54},{45,63,12},{45,126,21},{42,48,56},{42,9,80}};
uint32_t vmar_geo_e_abi(void){return 10000u;}
vmar_geo_status vmar_geo_e_sizes(int32_t op,size_t z[3]){if(!z||op<1||(size_t)op>sizeof dims/sizeof dims[0])return VMAR_GEO_ERR_ARGUMENT;memcpy(z,dims[op-1],sizeof dims[0]);return VMAR_GEO_OK;}
static vmar_geo_status parse(const double *a,vmar_geo_se3 *t){for(int i=12;i<14;i++)if(a[i]<1||a[i]>UINT32_MAX||floor(a[i])!=a[i])return VMAR_GEO_ERR_FRAME;memcpy(t->rotation.data,a,9*sizeof(double));memcpy(t->translation,a+9,3*sizeof(double));t->to_frame=(uint32_t)a[12];t->from_frame=(uint32_t)a[13];return VMAR_GEO_OK;}
vmar_geo_status vmar_geo_e_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc){
 size_t d[3];GTRY(vmar_geo_e_sizes(op,d));if(ac!=d[0]||bc!=d[1]||oc<d[2])return VMAR_GEO_ERR_CAPACITY;if(!a||!out||(bc&&!b))return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(a,ac)||(bc&&!finite_arr(b,bc)))return VMAR_GEO_ERR_NONFINITE;
 vmar_geo_se3 p[3],t;double z[80];for(size_t i=0;i<3;i++)GTRY(parse(a+14*i,p+i));
 switch(op){case 1:GTRY(vmar_geo_chain_compose(p,3,&t));memcpy(z,t.rotation.data,9*sizeof(double));memcpy(z+9,t.translation,3*sizeof(double));z[12]=t.to_frame;z[13]=t.from_frame;break;
 case 2:GTRY(vmar_geo_chain_compose(p,3,&t));GTRY(vmar_geo_se3_apply(&t,b,z));break;
 case 3:GTRY(vmar_geo_chain_jacobian(p,3,b,z,80));break;
 case 4:case 5:GTRY(vmar_geo_chain_tangents(p,3,a+42,bc/21,b,bc,z,80));break;
 case 6:GTRY(vmar_geo_chain_spatial(p,3,b,b+6,b+12,z));break;
 case 7:GTRY(vmar_geo_chain_proximity(p,3,b,b+3,b+6,z,80));break;
 default:return VMAR_GEO_ERR_ARGUMENT;}
 memcpy(out,z,d[2]*sizeof(double));return VMAR_GEO_OK;
}
void vmar_geo_e_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status){if(!status)return;if(!op||!ac||!bc||!oc||*ac<0||*bc<0||*oc<0){*status=VMAR_GEO_ERR_ARGUMENT;return;}*status=vmar_geo_e_eval(*op,a,(size_t)*ac,b,(size_t)*bc,out,(size_t)*oc);}

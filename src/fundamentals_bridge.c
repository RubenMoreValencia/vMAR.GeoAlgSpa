#include "geo_internal.h"
#include <limits.h>
_Static_assert(sizeof(int)==sizeof(int32_t) && INT_MAX==INT32_MAX,"R .C adapter requires 32-bit int");
/* Each row declares a,b,output logical lengths, in doubles. The index is
 * vmar_geo_a_operation. No native struct is part of this FFI protocol. */
static const size_t shapes[][3]={
 {0,0,0}, {2,0,2},{3,0,3},{2,2,1},{2,2,1},{3,3,3},{3,3,1},{2,2,2},{3,3,3},
 {3,0,9},{9,0,3},{2,2,4},{3,3,9},{4,2,4},{9,9,9},{1,0,2},{2,0,1},
 {2,2,2},{2,0,2},{2,2,2},{2,0,4},{4,0,2},{4,4,4},{4,0,4},{4,0,4},
 {3,1,4},{4,0,4},{4,3,3},{9,9,9},{9,0,9},{9,3,3},{9,0,3},
 {4,0,4},{4,4,4},{4,0,9},{9,0,4},{2,1,1},{9,1,1}
};
_Static_assert(sizeof(shapes)/sizeof(shapes[0])==VMAR_GEO_A_SO3_CHECK+1,"shape table mismatch");
uint32_t vmar_geo_a_abi(void){return 10000u;}
vmar_geo_status vmar_geo_a_sizes(int32_t op,size_t counts[3]){
    if(!counts||op<1||op>VMAR_GEO_A_SO3_CHECK)return VMAR_GEO_ERR_ARGUMENT;
    memcpy(counts,shapes[op],sizeof(shapes[0]));return VMAR_GEO_OK;
}
static vmar_geo_quat read_q(const double *x){return (vmar_geo_quat){x[0],x[1],x[2],x[3]};}
static vmar_geo_so2 read_r2(const double *x){return (vmar_geo_so2){x[0],x[1]};}
static vmar_geo_so3 read_r3(const double *x){vmar_geo_so3 z;memcpy(z.data,x,sizeof(z.data));return z;}
static void write_q(vmar_geo_quat q,double *z){z[0]=q.w;z[1]=q.x;z[2]=q.y;z[3]=q.z;}
static void write_r2(vmar_geo_so2 r,double *z){z[0]=r.c;z[1]=r.s;}
vmar_geo_status vmar_geo_a_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc){
    size_t sizes[3];GTRY(vmar_geo_a_sizes(op,sizes));
    if(ac!=sizes[0]||bc!=sizes[1]||oc<sizes[2])return VMAR_GEO_ERR_CAPACITY;
    if(!a||!out||(bc&&!b))return VMAR_GEO_ERR_ARGUMENT;
    double z[9];vmar_geo_so2 r,s,r2;vmar_geo_so3 m,n,r3;vmar_geo_quat q,p,qz;
    vmar_geo_axis_angle aa;vmar_geo_so3_quality quality;
    switch(op){
    case VMAR_GEO_A_UNIT2:GTRY(vmar_geo_vec2_unit(a,z));break;
    case VMAR_GEO_A_UNIT3:GTRY(vmar_geo_vec3_unit(a,z));break;
    case VMAR_GEO_A_WEDGE2:GTRY(vmar_geo_vec2_wedge(a,b,z));break;
    case VMAR_GEO_A_ANGLE2:GTRY(vmar_geo_vec2_signed_angle(a,b,z));break;
    case VMAR_GEO_A_CROSS3:GTRY(vmar_geo_vec3_cross(a,b,z));break;
    case VMAR_GEO_A_ANGLE3:GTRY(vmar_geo_vec3_angle(a,b,z));break;
    case VMAR_GEO_A_PROJECT2:GTRY(vmar_geo_vec2_project(a,b,z));break;
    case VMAR_GEO_A_PROJECT3:GTRY(vmar_geo_vec3_project(a,b,z));break;
    case VMAR_GEO_A_SKEW3:GTRY(vmar_geo_skew3(a,z));break;
    case VMAR_GEO_A_UNSKEW3:GTRY(vmar_geo_unskew3(a,z));break;
    case VMAR_GEO_A_OUTER2:GTRY(vmar_geo_tensor2_outer(a,b,z));break;
    case VMAR_GEO_A_OUTER3:GTRY(vmar_geo_tensor3_outer(a,b,z));break;
    case VMAR_GEO_A_REFRAME2:r=read_r2(b);GTRY(vmar_geo_tensor2_reframe(a,&r,z));break;
    case VMAR_GEO_A_REFRAME3:m=read_r3(b);GTRY(vmar_geo_tensor3_reframe(a,&m,z));break;
    case VMAR_GEO_A_SO2_FROM_ANGLE:GTRY(vmar_geo_so2_from_angle(a[0],&r2));write_r2(r2,z);break;
    case VMAR_GEO_A_SO2_TO_ANGLE:r=read_r2(a);GTRY(vmar_geo_so2_to_angle(&r,z));break;
    case VMAR_GEO_A_SO2_COMPOSE:r=read_r2(a);s=read_r2(b);GTRY(vmar_geo_so2_compose(&r,&s,&r2));write_r2(r2,z);break;
    case VMAR_GEO_A_SO2_INVERSE:r=read_r2(a);GTRY(vmar_geo_so2_inverse(&r,&r2));write_r2(r2,z);break;
    case VMAR_GEO_A_SO2_APPLY:r=read_r2(a);GTRY(vmar_geo_so2_apply(&r,b,z));break;
    case VMAR_GEO_A_SO2_TO_MATRIX:r=read_r2(a);GTRY(vmar_geo_so2_to_matrix(&r,z));break;
    case VMAR_GEO_A_SO2_FROM_MATRIX:GTRY(vmar_geo_so2_from_matrix(a,&r2));write_r2(r2,z);break;
    case VMAR_GEO_A_HAMILTON:q=read_q(a);p=read_q(b);GTRY(vmar_geo_quat_hamilton(&q,&p,&qz));write_q(qz,z);break;
    case VMAR_GEO_A_QUAT_CONJ:q=read_q(a);GTRY(vmar_geo_quat_conjugate(&q,&qz));write_q(qz,z);break;
    case VMAR_GEO_A_QUAT_INVERSE:q=read_q(a);GTRY(vmar_geo_quat_inverse(&q,&qz));write_q(qz,z);break;
    case VMAR_GEO_A_QUAT_FROM_AXIS_ANGLE:GTRY(vmar_geo_quat_from_axis_angle(a,b[0],&qz));write_q(qz,z);break;
    case VMAR_GEO_A_QUAT_TO_AXIS_ANGLE:q=read_q(a);GTRY(vmar_geo_quat_to_axis_angle(&q,&aa));memcpy(z,aa.axis,3*sizeof(double));z[3]=aa.angle;break;
    case VMAR_GEO_A_QUAT_APPLY:q=read_q(a);GTRY(vmar_geo_quat_apply(&q,b,z));break;
    case VMAR_GEO_A_SO3_COMPOSE:m=read_r3(a);n=read_r3(b);GTRY(vmar_geo_so3_compose(&m,&n,&r3));memcpy(z,r3.data,sizeof(r3.data));break;
    case VMAR_GEO_A_SO3_INVERSE:m=read_r3(a);GTRY(vmar_geo_so3_inverse(&m,&r3));memcpy(z,r3.data,sizeof(r3.data));break;
    case VMAR_GEO_A_SO3_APPLY:m=read_r3(a);GTRY(vmar_geo_so3_apply(&m,b,z));break;
    case VMAR_GEO_A_SO3_DIAGNOSTICS:m=read_r3(a);GTRY(vmar_geo_so3_diagnostics(&m,&quality));z[0]=quality.orthogonality_max;z[1]=quality.determinant;z[2]=quality.determinant_error;break;
    case VMAR_GEO_A_QUAT_NORMALIZE:q=read_q(a);GTRY(vmar_geo_quat_normalize(&q,&qz));write_q(qz,z);break;
    case VMAR_GEO_A_QUAT_COMPOSE:q=read_q(a);p=read_q(b);GTRY(vmar_geo_quat_multiply(&q,&p,&qz));write_q(qz,z);break;
    case VMAR_GEO_A_QUAT_TO_SO3:q=read_q(a);GTRY(vmar_geo_quat_to_so3(&q,&r3));memcpy(z,r3.data,sizeof(r3.data));break;
    case VMAR_GEO_A_SO3_TO_QUAT:m=read_r3(a);GTRY(vmar_geo_so3_to_quat(&m,&qz));write_q(qz,z);break;
    case VMAR_GEO_A_SO2_CHECK:r=read_r2(a);GTRY(vmar_geo_so2_check(&r,b[0]));z[0]=1.;break;
    case VMAR_GEO_A_SO3_CHECK:m=read_r3(a);GTRY(vmar_geo_rotation_check(&m,b[0]));z[0]=1.;break;
    default:return VMAR_GEO_ERR_ARGUMENT;
    }
    memcpy(out,z,sizes[2]*sizeof(double));return VMAR_GEO_OK;
}
void vmar_geo_a_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status){
    if(!status)return;
    *status=VMAR_GEO_ERR_ARGUMENT;
    if(!op||!ac||!bc||!oc)return;
    if(*ac<0||*bc<0||*oc<0){*status=VMAR_GEO_ERR_CAPACITY;return;}
    *status=(int)vmar_geo_a_eval((int32_t)*op,a,(size_t)*ac,b,(size_t)*bc,out,(size_t)*oc);
}

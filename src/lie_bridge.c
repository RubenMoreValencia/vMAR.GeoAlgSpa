#include "geo_internal.h"
#include <limits.h>
_Static_assert(sizeof(int)==sizeof(int32_t)&&INT_MAX==INT32_MAX,"R .C adapter requires 32-bit int");
static const size_t table[][3]={
 {0,0,0},
 {1,0,4},
 {4,0,1},
 {3,0,9},
 {9,0,3},
 {3,0,9},
 {9,0,3},
 {6,0,16},
 {16,0,6},
 {1,0,2},
 {2,0,1},
 {3,0,9},
 {9,0,3},
 {3,2,6},
 {6,0,3},
 {1,0,6},
 {6,6,6},
 {6,0,6},
 {6,2,2},
 {6,0,9},
 {6,2,14},
 {14,0,6},
 {1,0,14},
 {14,14,14},
 {14,0,14},
 {14,3,3},
 {14,0,36},
 {2,0,1},
 {9,0,9},
 {1,0,1},
 {3,0,9},
 {3,0,9},
 {6,0,36},
 {1,0,1},
 {1,0,1},
 {3,0,9},
 {3,0,9},
 {3,0,9},
 {3,0,9},
 {6,0,36},
 {6,0,36}
};
_Static_assert(sizeof(table)/sizeof(table[0])==VMAR_GEO_B_SE3_JR+1,"B shape table mismatch");
uint32_t vmar_geo_b_abi(void){return 10000u;}
vmar_geo_status vmar_geo_b_sizes(int32_t op,size_t counts[3]){
    if(!counts||op<1||op>VMAR_GEO_B_SE3_JR)return VMAR_GEO_ERR_ARGUMENT;
    memcpy(counts,table[op],sizeof table[0]);return VMAR_GEO_OK;
}
static vmar_geo_status frame(double d,uint32_t *out){
    if(!isfinite(d)||d<1||d>UINT32_MAX||floor(d)!=d)return VMAR_GEO_ERR_FRAME;
    *out=(uint32_t)d;return VMAR_GEO_OK;
}
static vmar_geo_status pose2(const double *a,vmar_geo_se2 *p){
    p->rotation=(vmar_geo_so2){a[0],a[1]};memcpy(p->translation,a+2,2*sizeof(double));
    GTRY(frame(a[4],&p->to_frame));return frame(a[5],&p->from_frame);
}
static vmar_geo_status pose3(const double *a,vmar_geo_se3 *p){
    memcpy(p->rotation.data,a,9*sizeof(double));memcpy(p->translation,a+9,3*sizeof(double));
    GTRY(frame(a[12],&p->to_frame));return frame(a[13],&p->from_frame);
}
static void write2(const vmar_geo_se2 *p,double *z){z[0]=p->rotation.c;z[1]=p->rotation.s;memcpy(z+2,p->translation,2*sizeof(double));z[4]=p->to_frame;z[5]=p->from_frame;}
static void write3(const vmar_geo_se3 *p,double *z){memcpy(z,p->rotation.data,9*sizeof(double));memcpy(z+9,p->translation,3*sizeof(double));z[12]=p->to_frame;z[13]=p->from_frame;}
vmar_geo_status vmar_geo_b_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc){
    size_t sz[3];GTRY(vmar_geo_b_sizes(op,sz));if(ac!=sz[0]||bc!=sz[1]||oc<sz[2])return VMAR_GEO_ERR_CAPACITY;
    if(!a||!out||(bc&&!b))return VMAR_GEO_ERR_ARGUMENT;
    GTRY(geo_env());
    double z[36];vmar_geo_so2 r2;vmar_geo_so3 r3;vmar_geo_se2 p2,q2,s2;vmar_geo_se3 p3,q3,s3;uint32_t to,from;
    switch(op){
    case VMAR_GEO_B_SO2_HAT:GTRY(vmar_geo_lie_hat(VMAR_GEO_SO2,a,ac,z,oc));break;
    case VMAR_GEO_B_SO2_VEE:GTRY(vmar_geo_lie_vee(VMAR_GEO_SO2,a,ac,z,oc));break;
    case VMAR_GEO_B_SO3_HAT:GTRY(vmar_geo_lie_hat(VMAR_GEO_SO3,a,ac,z,oc));break;
    case VMAR_GEO_B_SO3_VEE:GTRY(vmar_geo_lie_vee(VMAR_GEO_SO3,a,ac,z,oc));break;
    case VMAR_GEO_B_SE2_HAT:GTRY(vmar_geo_lie_hat(VMAR_GEO_SE2,a,ac,z,oc));break;
    case VMAR_GEO_B_SE2_VEE:GTRY(vmar_geo_lie_vee(VMAR_GEO_SE2,a,ac,z,oc));break;
    case VMAR_GEO_B_SE3_HAT:GTRY(vmar_geo_lie_hat(VMAR_GEO_SE3,a,ac,z,oc));break;
    case VMAR_GEO_B_SE3_VEE:GTRY(vmar_geo_lie_vee(VMAR_GEO_SE3,a,ac,z,oc));break;
    case VMAR_GEO_B_SO2_EXP:GTRY(vmar_geo_so2_from_angle(a[0],&r2));z[0]=r2.c;z[1]=r2.s;break;
    case VMAR_GEO_B_SO2_LOG:r2=(vmar_geo_so2){a[0],a[1]};GTRY(vmar_geo_so2_to_angle(&r2,z));break;
    case VMAR_GEO_B_SO3_EXP:GTRY(vmar_geo_so3_exp(a,&r3));memcpy(z,r3.data,sizeof r3.data);break;
    case VMAR_GEO_B_SO3_LOG:memcpy(r3.data,a,sizeof r3.data);GTRY(vmar_geo_so3_log(&r3,z));break;
    case VMAR_GEO_B_SE2_EXP:GTRY(frame(b[0],&to));GTRY(frame(b[1],&from));GTRY(vmar_geo_se2_exp(a,to,from,&s2));write2(&s2,z);break;
    case VMAR_GEO_B_SE2_LOG:GTRY(pose2(a,&p2));GTRY(vmar_geo_se2_log(&p2,z));break;
    case VMAR_GEO_B_SE2_IDENTITY:GTRY(frame(a[0],&to));GTRY(vmar_geo_se2_identity(to,&s2));write2(&s2,z);break;
    case VMAR_GEO_B_SE2_COMPOSE:GTRY(pose2(a,&p2));GTRY(pose2(b,&q2));GTRY(vmar_geo_se2_compose(&p2,&q2,&s2));write2(&s2,z);break;
    case VMAR_GEO_B_SE2_INVERSE:GTRY(pose2(a,&p2));GTRY(vmar_geo_se2_inverse(&p2,&s2));write2(&s2,z);break;
    case VMAR_GEO_B_SE2_APPLY:GTRY(pose2(a,&p2));GTRY(vmar_geo_se2_apply(&p2,b,z));break;
    case VMAR_GEO_B_SE2_ADJOINT:GTRY(pose2(a,&p2));GTRY(vmar_geo_se2_adjoint(&p2,z));break;
    case VMAR_GEO_B_SE3_EXP:GTRY(frame(b[0],&to));GTRY(frame(b[1],&from));GTRY(vmar_geo_se3_exp(a,to,from,&s3));write3(&s3,z);break;
    case VMAR_GEO_B_SE3_LOG:GTRY(pose3(a,&p3));GTRY(vmar_geo_se3_log(&p3,z));break;
    case VMAR_GEO_B_SE3_IDENTITY:GTRY(frame(a[0],&to));GTRY(vmar_geo_se3_identity(to,&s3));write3(&s3,z);break;
    case VMAR_GEO_B_SE3_COMPOSE:GTRY(pose3(a,&p3));GTRY(pose3(b,&q3));GTRY(vmar_geo_se3_compose(&p3,&q3,&s3));write3(&s3,z);break;
    case VMAR_GEO_B_SE3_INVERSE:GTRY(pose3(a,&p3));GTRY(vmar_geo_se3_inverse(&p3,&s3));write3(&s3,z);break;
    case VMAR_GEO_B_SE3_APPLY:GTRY(pose3(a,&p3));GTRY(vmar_geo_se3_apply(&p3,b,z));break;
    case VMAR_GEO_B_SE3_ADJOINT:GTRY(pose3(a,&p3));GTRY(vmar_geo_se3_adjoint(&p3,z));break;
    case VMAR_GEO_B_SO2_ADJOINT:r2=(vmar_geo_so2){a[0],a[1]};GTRY(vmar_geo_so2_adjoint(&r2,z));break;
    case VMAR_GEO_B_SO3_ADJOINT:memcpy(r3.data,a,sizeof r3.data);GTRY(vmar_geo_so3_adjoint(&r3,z));break;
    case VMAR_GEO_B_SO2_AD:GTRY(vmar_geo_lie_ad(VMAR_GEO_SO2,a,ac,z,oc));break;
    case VMAR_GEO_B_SO3_AD:GTRY(vmar_geo_lie_ad(VMAR_GEO_SO3,a,ac,z,oc));break;
    case VMAR_GEO_B_SE2_AD:GTRY(vmar_geo_lie_ad(VMAR_GEO_SE2,a,ac,z,oc));break;
    case VMAR_GEO_B_SE3_AD:GTRY(vmar_geo_lie_ad(VMAR_GEO_SE3,a,ac,z,oc));break;
    case VMAR_GEO_B_SO2_JL:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SO2,a,ac,0,z,oc));break;
    case VMAR_GEO_B_SO2_JR:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SO2,a,ac,1,z,oc));break;
    case VMAR_GEO_B_SO3_JL:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SO3,a,ac,0,z,oc));break;
    case VMAR_GEO_B_SO3_JR:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SO3,a,ac,1,z,oc));break;
    case VMAR_GEO_B_SE2_JL:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SE2,a,ac,0,z,oc));break;
    case VMAR_GEO_B_SE2_JR:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SE2,a,ac,1,z,oc));break;
    case VMAR_GEO_B_SE3_JL:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SE3,a,ac,0,z,oc));break;
    case VMAR_GEO_B_SE3_JR:GTRY(vmar_geo_lie_jacobian(VMAR_GEO_SE3,a,ac,1,z,oc));break;
    default:return VMAR_GEO_ERR_ARGUMENT;
    }
    memcpy(out,z,sz[2]*sizeof(double));return VMAR_GEO_OK;
}
void vmar_geo_b_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status){
    if(!status)return;
    if(!op||!ac||!bc||!oc||*ac<0||*bc<0||*oc<0){*status=VMAR_GEO_ERR_ARGUMENT;return;}
    *status=vmar_geo_b_eval(*op,a,(size_t)*ac,b,(size_t)*bc,out,(size_t)*oc);
}

uint32_t vmar_geo_h_abi(void){return 10000u;}

void vmar_geo_lie_jacobian_h_workspace_bridge(int *group,int *matrix_doubles,
    int *workspace_doubles,int *status){
    if(!status)return;
    if(!group||!matrix_doubles||!workspace_doubles){*status=VMAR_GEO_ERR_ARGUMENT;return;}
    size_t m=0,w=0,i=0;
    vmar_geo_status s=vmar_geo_lie_jacobian_h_workspace((vmar_geo_group)*group,&m,&w,&i);
    if(s!=VMAR_GEO_OK){*status=s;return;}
    if(m>(size_t)INT_MAX||w>(size_t)INT_MAX||i>256){*status=VMAR_GEO_ERR_CAPACITY;return;}
    *matrix_doubles=(int)m;*workspace_doubles=(int)w;*status=VMAR_GEO_OK;
}

void vmar_geo_lie_jacobian_h_bridge(int *group,double *x,int *xc,int *right,
    double *out,int *oc,double *workspace,int *workspace_capacity,
    int *iteration_budget,int *status){
    if(!status)return;
    if(!group||!xc||!right||!oc||!workspace_capacity||!iteration_budget||
       *xc<0||*oc<0||*workspace_capacity<0||*iteration_budget<=0){
        *status=VMAR_GEO_ERR_ARGUMENT;return;
    }
    size_t m=0,w=0,index_count=0;
    vmar_geo_status s=vmar_geo_lie_jacobian_h_workspace((vmar_geo_group)*group,&m,&w,&index_count);
    if(s!=VMAR_GEO_OK){*status=s;return;}
    if(index_count>256){*status=VMAR_GEO_ERR_CAPACITY;return;}
    size_t index_workspace[256];
    *status=vmar_geo_lie_jacobian_h((vmar_geo_group)*group,x,(size_t)*xc,*right,
        out,(size_t)*oc,workspace,(size_t)*workspace_capacity,index_workspace,256,
        (size_t)*iteration_budget);
}

#include "geo_internal.h"
static int finite_pose(const vmar_geo_se3 *p){return p&&p->to_frame&&p->from_frame&&finite_arr(p->rotation.data,9)&&finite_arr(p->translation,3);}
vmar_geo_status vmar_geo_quat_to_so3(const vmar_geo_quat *q,vmar_geo_so3 *out){
    if(!q||!out)return VMAR_GEO_ERR_ARGUMENT;
    vmar_geo_quat z;GTRY(vmar_geo_quat_normalize(q,&z));
    double w=z.w,x=z.x,y=z.y,t=z.z;
    vmar_geo_so3 r={{1-2*(y*y+t*t),2*(x*y-w*t),2*(x*t+w*y),
      2*(x*y+w*t),1-2*(x*x+t*t),2*(y*t-w*x),
      2*(x*t-w*y),2*(y*t+w*x),1-2*(x*x+y*y)}};
    if(!finite_arr(r.data,9))return VMAR_GEO_ERR_NONFINITE;
    *out=r;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so3_to_quat(const vmar_geo_so3 *r,vmar_geo_quat *out){
    if(!r||!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_rotation_check(r,1e-9));
    const double *m=r->data;double tr=m[0]+m[4]+m[8];vmar_geo_quat z;
    if(tr>0){double s=2*sqrt(fmax(0,tr+1));if(s<DBL_MIN)return VMAR_GEO_ERR_GEOMETRY;
        z=(vmar_geo_quat){.25*s,(m[7]-m[5])/s,(m[2]-m[6])/s,(m[3]-m[1])/s};}
    else if(m[0]>=m[4]&&m[0]>=m[8]){double s=2*sqrt(fmax(0,1+m[0]-m[4]-m[8]));if(s<DBL_MIN)return VMAR_GEO_ERR_GEOMETRY;
        z=(vmar_geo_quat){(m[7]-m[5])/s,.25*s,(m[1]+m[3])/s,(m[2]+m[6])/s};}
    else if(m[4]>=m[8]){double s=2*sqrt(fmax(0,1+m[4]-m[0]-m[8]));if(s<DBL_MIN)return VMAR_GEO_ERR_GEOMETRY;
        z=(vmar_geo_quat){(m[2]-m[6])/s,(m[1]+m[3])/s,.25*s,(m[5]+m[7])/s};}
    else {double s=2*sqrt(fmax(0,1+m[8]-m[0]-m[4]));if(s<DBL_MIN)return VMAR_GEO_ERR_GEOMETRY;
        z=(vmar_geo_quat){(m[3]-m[1])/s,(m[2]+m[6])/s,(m[5]+m[7])/s,.25*s};}
    return vmar_geo_quat_normalize(&z,out);
}
vmar_geo_status vmar_geo_so3_exp(const double w[3],vmar_geo_so3 *out){
    if(!w||!out)return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(w,3))return VMAR_GEO_ERR_NONFINITE;
    double theta;GTRY(length(w,3,&theta));if(!isfinite(theta))return VMAR_GEO_ERR_NONFINITE;
    double a,b,u[3],K[9],K2[9];
    if(theta<1e-3){double t2=theta*theta;a=1-t2/6+t2*t2/120;b=.5-t2/24+t2*t2/720;memcpy(u,w,sizeof u);}
    else{a=sin(theta);double sh=sin(theta/2);b=2*sh*sh;for(int i=0;i<3;i++)u[i]=w[i]/theta;}
    GTRY(vmar_geo_skew3(u,K));GTRY(mm3(K,K,K2));vmar_geo_so3 r;
    for(size_t i=0;i<9;i++)r.data[i]=(i%4==0?1.0:0.0)+a*K[i]+b*K2[i];
    if(!finite_arr(r.data,9))return VMAR_GEO_ERR_NONFINITE;
    *out=r;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so3_log(const vmar_geo_so3 *r,double omega[3]){
    if(!r||!omega)return VMAR_GEO_ERR_ARGUMENT;vmar_geo_quat q;GTRY(vmar_geo_so3_to_quat(r,&q));
    double v[3]={q.x,q.y,q.z},vn;GTRY(length(v,3,&vn));double theta=2*atan2(vn,q.w);
    double factor=(vn<1e-12)?(2.0+vn*vn/3.0):(theta/vn);
    double z[3]={factor*v[0],factor*v[1],factor*v[2]};
    if(!finite_arr(z,3))return VMAR_GEO_ERR_NONFINITE;
    memcpy(omega,z,sizeof(z));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se3_identity(uint32_t frame,vmar_geo_se3 *out){
    if(!out||!frame)return VMAR_GEO_ERR_ARGUMENT;
    vmar_geo_se3 z={0};z.to_frame=z.from_frame=frame;z.rotation.data[0]=z.rotation.data[4]=z.rotation.data[8]=1;
    *out=z;return VMAR_GEO_OK;
}
static vmar_geo_status valid_pose(const vmar_geo_se3 *p){
    if(!p)return VMAR_GEO_ERR_ARGUMENT;if(!p->to_frame||!p->from_frame)return VMAR_GEO_ERR_FRAME;
    if(!finite_pose(p))return VMAR_GEO_ERR_NONFINITE;
    return vmar_geo_rotation_check(&p->rotation,1e-9);
}
vmar_geo_status vmar_geo_se3_compose(const vmar_geo_se3 *a,const vmar_geo_se3 *b,vmar_geo_se3 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(valid_pose(a));GTRY(valid_pose(b));
    if(a->from_frame!=b->to_frame)return VMAR_GEO_ERR_FRAME;
    vmar_geo_se3 z={0};z.to_frame=a->to_frame;z.from_frame=b->from_frame;
    GTRY(mm3(a->rotation.data,b->rotation.data,z.rotation.data));
    double t[3];GTRY(mv3(a->rotation.data,b->translation,t));
    for(int i=0;i<3;i++)z.translation[i]=a->translation[i]+t[i];
    if(!finite_arr(z.translation,3))return VMAR_GEO_ERR_NONFINITE;
    *out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se3_inverse(const vmar_geo_se3 *p,vmar_geo_se3 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(valid_pose(p));
    vmar_geo_se3 z={0};z.to_frame=p->from_frame;z.from_frame=p->to_frame;
    double workspace[9];NTRY(vmar_na_transpose(nm(p->rotation.data,3,3),nmm(z.rotation.data,3,3),(vmar_na_workspace){workspace,9}));
    GTRY(mv3(z.rotation.data,p->translation,z.translation));
    for(int i=0;i<3;i++)z.translation[i]=-z.translation[i];
    *out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se3_apply(const vmar_geo_se3 *p,const double point[3],double out[3]){
    if(!point||!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(valid_pose(p));
    if(!finite_arr(point,3))return VMAR_GEO_ERR_NONFINITE;
    double x[3];GTRY(mv3(p->rotation.data,point,x));
    for(int i=0;i<3;i++)x[i]+=p->translation[i];
    if(!finite_arr(x,3))return VMAR_GEO_ERR_NONFINITE;
    memcpy(out,x,sizeof(x));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se3_exp(const double xi[6],uint32_t to_frame,uint32_t from_frame,vmar_geo_se3 *out){
    if(!xi||!out)return VMAR_GEO_ERR_ARGUMENT;if(!to_frame||!from_frame)return VMAR_GEO_ERR_FRAME;
    if(!finite_arr(xi,6))return VMAR_GEO_ERR_NONFINITE;
    double theta;GTRY(length(xi,3,&theta));double b,c,u[3];
    if(theta<1e-3){double t2=theta*theta;b=.5-t2/24+t2*t2/720;c=1.0/6-t2/120+t2*t2/5040;memcpy(u,xi,sizeof u);}
    else{double sh=sin(theta/2);b=2*sh*(sh/theta);c=1-sin(theta)/theta;for(int i=0;i<3;i++)u[i]=xi[i]/theta;}
    vmar_geo_se3 z={0};z.to_frame=to_frame;z.from_frame=from_frame;
    GTRY(vmar_geo_so3_exp(xi,&z.rotation));
    double K[9],K2[9],J[9];GTRY(vmar_geo_skew3(u,K));GTRY(mm3(K,K,K2));
    for(size_t i=0;i<9;i++)J[i]=(i%4==0?1.0:0.0)+b*K[i]+c*K2[i];
    GTRY(mv3(J,xi+3,z.translation));
    if(!finite_arr(z.translation,3))return VMAR_GEO_ERR_NONFINITE;
    *out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se3_log(const vmar_geo_se3 *pose,double xi[6]){
    if(!xi)return VMAR_GEO_ERR_ARGUMENT;GTRY(valid_pose(pose));
    double w[3];GTRY(vmar_geo_so3_log(&pose->rotation,w));double theta;GTRY(length(w,3,&theta));double t2=theta*theta;
    double d;if(theta<1e-3)d=1.0/12+t2/720+t2*t2/30240;
    else d=(1-(theta/2)/tan(theta/2))/t2;
    double K[9],K2[9],Jinv[9],z[6];GTRY(vmar_geo_skew3(w,K));GTRY(mm3(K,K,K2));
    for(size_t i=0;i<9;i++)Jinv[i]=(i%4==0?1.0:0.0)-.5*K[i]+d*K2[i];
    memcpy(z,w,sizeof w);GTRY(mv3(Jinv,pose->translation,z+3));
    memcpy(xi,z,sizeof(z));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se3_adjoint(const vmar_geo_se3 *pose,double out[36]){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(valid_pose(pose));
    double K[9],KR[9];GTRY(vmar_geo_skew3(pose->translation,K));GTRY(mm3(K,pose->rotation.data,KR));double m[36]={0};
    for(int i=0;i<3;i++)for(int j=0;j<3;j++){
        m[i*6+j]=pose->rotation.data[i*3+j];m[(i+3)*6+j]=KR[i*3+j];m[(i+3)*6+j+3]=pose->rotation.data[i*3+j];
    }
    memcpy(out,m,sizeof(m));return VMAR_GEO_OK;
}

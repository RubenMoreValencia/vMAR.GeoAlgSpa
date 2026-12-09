#include <vmar_geoalgspa/geoalgspa.h>
#include <string.h>
#include <stdint.h>
static vmar_geo_se3 parse_pose(const double *a,int to,int from){
    vmar_geo_se3 z={0};memcpy(z.rotation.data,a,9*sizeof(double));
    memcpy(z.translation,a+9,3*sizeof(double));
    z.to_frame=(uint32_t)to;z.from_frame=(uint32_t)from;return z;
}
static void pose_array(const vmar_geo_se3 *z,double *out){
    memcpy(out,z->rotation.data,9*sizeof(double));memcpy(out+9,z->translation,3*sizeof(double));
}
void vmar_geo_bridge(int *op,double *a,double *b,double *out,int *frames,int *status){
    if(!status)return;*status=VMAR_GEO_ERR_ARGUMENT;
    if(!op||!a||!b||!out||!frames)return;
    if(frames[0]<0||frames[1]<0||frames[2]<0||frames[3]<0){*status=VMAR_GEO_ERR_FRAME;return;}
    double z[36]={0};int newframes[4];memcpy(newframes,frames,sizeof(newframes));
    vmar_geo_status s=VMAR_GEO_ERR_ARGUMENT;
    vmar_geo_quat q={a[0],a[1],a[2],a[3]},p={b[0],b[1],b[2],b[3]},r;
    vmar_geo_so3 rot;vmar_geo_se3 pose,other,answer;
    switch(*op){
      case 1:s=vmar_geo_quat_normalize(&q,&r);if(s==0){z[0]=r.w;z[1]=r.x;z[2]=r.y;z[3]=r.z;}break;
      case 2:s=vmar_geo_quat_multiply(&q,&p,&r);if(s==0){z[0]=r.w;z[1]=r.x;z[2]=r.y;z[3]=r.z;}break;
      case 3:s=vmar_geo_so3_exp(a,&rot);if(s==0)memcpy(z,rot.data,9*sizeof(double));break;
      case 4:memcpy(rot.data,a,9*sizeof(double));s=vmar_geo_so3_log(&rot,z);break;
      case 5:pose=parse_pose(a,frames[0],frames[1]);other=parse_pose(b,frames[2],frames[3]);
        s=vmar_geo_se3_compose(&pose,&other,&answer);if(s==0){pose_array(&answer,z);newframes[0]=(int)answer.to_frame;newframes[1]=(int)answer.from_frame;}break;
      case 6:pose=parse_pose(a,frames[0],frames[1]);s=vmar_geo_se3_inverse(&pose,&answer);
        if(s==0){pose_array(&answer,z);newframes[0]=(int)answer.to_frame;newframes[1]=(int)answer.from_frame;}break;
      case 7:pose=parse_pose(a,frames[0],frames[1]);s=vmar_geo_se3_apply(&pose,b,z);break;
      case 8:s=vmar_geo_se3_exp(a,(uint32_t)frames[0],(uint32_t)frames[1],&answer);
        if(s==0)pose_array(&answer,z);break;
      case 9:pose=parse_pose(a,frames[0],frames[1]);s=vmar_geo_se3_log(&pose,z);break;
      case 10:pose=parse_pose(a,frames[0],frames[1]);s=vmar_geo_se3_adjoint(&pose,z);break;
      case 11:s=vmar_geo_quat_to_so3(&q,&rot);if(s==0)memcpy(z,rot.data,9*sizeof(double));break;
      case 12:memcpy(rot.data,a,9*sizeof(double));s=vmar_geo_so3_to_quat(&rot,&r);
        if(s==0){z[0]=r.w;z[1]=r.x;z[2]=r.y;z[3]=r.z;}break;
      default:break;
    }
    *status=(int)s;
    if(s==VMAR_GEO_OK){size_t n=*op==10?36:12;memcpy(out,z,n*sizeof(double));memcpy(frames,newframes,sizeof(newframes));}
}

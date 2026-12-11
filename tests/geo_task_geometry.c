#include <vmar_geoalgspa/geoalgspa.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static int close_to(double a,double b,double tol){return fabs(a-b)<=tol*(1.0+fabs(b));}
static void mm6(const double *a,const double *b,double *c){for(int i=0;i<6;i++)for(int j=0;j<6;j++){double x=0;for(int k=0;k<6;k++)x+=a[6*i+k]*b[6*k+j];c[6*i+j]=x;}}
static int pose_from(const double xi[6],uint32_t frame,vmar_geo_se3 *p){return vmar_geo_se3_exp(xi,frame,frame,p)==VMAR_GEO_OK;}
int main(void){
    const double zero[6]={0}, ref_xi[6]={0}, actual_xi[6]={.2,-.1,.05,.3,-.4,.2};
    vmar_geo_se3 ref,actual;
    if(!pose_from(ref_xi,7,&ref)||!pose_from(actual_xi,7,&actual))return 1;
    double e[6];
    if(vmar_geo_se3_pose_error(&ref,&actual,e)!=VMAR_GEO_OK)return 2;
    for(int i=0;i<6;i++)if(!close_to(e[i],actual_xi[i],2e-13))return 3;
    vmar_geo_se3 wrong=actual;wrong.from_frame=8;
    double sentinel[6]={9,9,9,9,9,9};
    if(vmar_geo_se3_pose_error(&ref,&wrong,sentinel)!=VMAR_GEO_ERR_FRAME)return 4;
    for(int i=0;i<6;i++)if(sentinel[i]!=9)return 5;
    double jl[36],jr[36],inv[36],prod[36];
    if(vmar_geo_lie_jacobian(VMAR_GEO_SE3,zero,6,0,jl,36)!=VMAR_GEO_OK)return 6;
    if(vmar_geo_se3_log_differential(zero,0,inv)!=VMAR_GEO_OK)return 7;
    for(int i=0;i<36;i++)if(!close_to(inv[i],(i/6==i%6)?1:0,1e-14))return 8;
    if(vmar_geo_lie_jacobian(VMAR_GEO_SE3,actual_xi,6,0,jl,36)!=VMAR_GEO_OK||
       vmar_geo_lie_jacobian(VMAR_GEO_SE3,actual_xi,6,1,jr,36)!=VMAR_GEO_OK)return 9;
    if(vmar_geo_se3_log_differential(actual_xi,0,inv)!=VMAR_GEO_OK)return 10;
    mm6(jl,inv,prod);for(int i=0;i<36;i++)if(!close_to(prod[i],(i/6==i%6)?1:0,2e-12))return 11;
    if(vmar_geo_se3_log_differential(actual_xi,1,inv)!=VMAR_GEO_OK)return 12;
    mm6(jr,inv,prod);for(int i=0;i<36;i++)if(!close_to(prod[i],(i/6==i%6)?1:0,2e-12))return 13;
    double near0[6]={1e-10,-2e-10,3e-10,1,-2,3},nearpi[6]={acos(-1.0)-1e-7,0,0,.1,.2,.3};
    if(vmar_geo_se3_log_differential(near0,1,inv)!=VMAR_GEO_OK||
       vmar_geo_se3_log_differential(nearpi,1,inv)!=VMAR_GEO_OK)return 14;
    double atpi[6]={acos(-1.0),0,0,0,0,0};
    if(vmar_geo_se3_log_differential(atpi,1,inv)!=VMAR_GEO_ERR_GEOMETRY)return 15;
    double beyond[6]={acos(-1.0)+1e-6,0,0,0,0,0};
    if(vmar_geo_se3_log_differential(beyond,1,inv)!=VMAR_GEO_ERR_RANGE)return 16;
    if(vmar_geo_se3_log_differential(actual_xi,2,inv)!=VMAR_GEO_ERR_ARGUMENT)return 17;
    /* Check right-trivialized derivative against a centered local perturbation. */
    if(vmar_geo_se3_log_differential(actual_xi,1,inv)!=VMAR_GEO_OK)return 24;
    double delta[6]={.4,-.2,.1,-.3,.2,.5}, pred[6]={0}, plus[6],minus[6],scaled[6];
    for(int i=0;i<6;i++)for(int j=0;j<6;j++)pred[i]+=inv[6*i+j]*delta[j];
    const double h=1e-6;
    for(int i=0;i<6;i++)scaled[i]=h*delta[i];
    vmar_geo_se3 base,step,tmp;
    if(!pose_from(actual_xi,7,&base)||vmar_geo_se3_exp(scaled,7,7,&step)!=VMAR_GEO_OK||
       vmar_geo_se3_compose(&base,&step,&tmp)!=VMAR_GEO_OK||vmar_geo_se3_log(&tmp,plus)!=VMAR_GEO_OK)return 18;
    for(int i=0;i<6;i++)scaled[i]=-h*delta[i];
    if(vmar_geo_se3_exp(scaled,7,7,&step)!=VMAR_GEO_OK||vmar_geo_se3_compose(&base,&step,&tmp)!=VMAR_GEO_OK||vmar_geo_se3_log(&tmp,minus)!=VMAR_GEO_OK)return 19;
    for(int i=0;i<6;i++){double fd=(plus[i]-minus[i])/(2*h);if(!close_to(fd,pred[i],2e-7)){fprintf(stderr,"FD row %d got %.17g pred %.17g\n",i,fd,pred[i]);return 20;}}
    double a[14],b[14],fout[36];memcpy(a,ref.rotation.data,9*sizeof(double));memcpy(a+9,ref.translation,3*sizeof(double));a[12]=a[13]=7;
    memcpy(b,actual.rotation.data,9*sizeof(double));memcpy(b+9,actual.translation,3*sizeof(double));b[12]=b[13]=7;
    size_t dims[3];if(vmar_geo_f_abi()!=10000||vmar_geo_f_sizes(1,dims)!=0||dims[0]!=14||dims[1]!=14||dims[2]!=6)return 21;
    int fs=vmar_geo_f_eval(1,a,14,b,14,fout,36);if(fs!=0){fprintf(stderr,"F status %d\n",fs);return 22;}
    for(int i=0;i<6;i++)if(!close_to(fout[i],e[i],2e-13))return 23;
    puts("GEO-H02 pose error and SE3 log differential PASS");return 0;
}

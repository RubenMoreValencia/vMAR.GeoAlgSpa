#include <vmar_geoalgspa/geoalgspa.h>
#include <vmar_geoalgspa/spatial.h>
#include <vmar_numalg/numalg.h>
#include <math.h>
#include <stdio.h>
int main(void){
    const double a[3]={1,0,0},b[3]={0,1,0};double c[3],norm;
    if(vmar_geo_vec3_cross(a,b,c)!=VMAR_GEO_OK)return 1;
    if(vmar_na_norm_l2((vmar_na_vec){c,3,1,3},&norm)!=VMAR_NA_OK)return 2;
    if(norm!=1||c[2]!=1)return 3;
    vmar_geo_so2 r;
    if(vmar_geo_so2_from_angle(acos(-1.)/2,&r)!=VMAR_GEO_OK)return 4;
    if(vmar_geo_so2_apply(&r,a,c)!=VMAR_GEO_OK)return 5;
    if(fabs(c[0])>1e-14||fabs(c[1]-1)>1e-14)return 6;
    const vmar_geo_quat q={1,2,3,4},p={5,6,7,8};vmar_geo_quat product;
    if(vmar_geo_quat_hamilton(&q,&p,&product)!=VMAR_GEO_OK)return 7;
    if(product.w!=-60||product.x!=12||product.y!=30||product.z!=24)return 8;
    printf("Installed C23 consumer PASS: NumAlg norm=%.17g; SO2=(%.17g,%.17g); Hamilton=(%.17g,%.17g,%.17g,%.17g)\n",norm,c[0],c[1],product.w,product.x,product.y,product.z);
    const double xi[3]={.2,1.,2.};vmar_geo_se2 pose,inv,identity;double J[9];
    if(vmar_geo_se2_exp(xi,1,2,&pose)!=VMAR_GEO_OK)return 9;
    if(vmar_geo_se2_inverse(&pose,&inv)!=VMAR_GEO_OK)return 10;
    if(vmar_geo_se2_compose(&pose,&inv,&identity)!=VMAR_GEO_OK)return 11;
    if(identity.from_frame!=1||identity.to_frame!=1||fabs(identity.translation[0])>1e-13||fabs(identity.translation[1])>1e-13)return 12;
    if(vmar_geo_lie_jacobian(VMAR_GEO_SE2,xi,3,0,J,9)!=VMAR_GEO_OK)return 13;
    if(J[0]!=1||!isfinite(J[8]))return 14;
    printf("Installed MP-F3-B C23 consumer PASS: SE2 identity and Lie Jacobian\n");
    const double twist[6]={.2,.1,-.1,1,2,3},v[6]={1,2,3,4,5,6},f[6]={6,5,4,3,2,1};
    vmar_geo_se3 spatial_pose; double va[6],fa[6],power;
    if(vmar_geo_se3_exp(twist,1,2,&spatial_pose)!=VMAR_GEO_OK)return 15;
    if(vmar_geo_spatial_motion(&spatial_pose,v,va)!=VMAR_GEO_OK)return 16;
    if(vmar_geo_spatial_force(&spatial_pose,f,fa)!=VMAR_GEO_OK)return 17;
    if(vmar_geo_spatial_power(va,fa,&power)!=VMAR_GEO_OK||fabs(power-56)>1e-12)return 18;
    printf("Installed MP-F3-C C23 consumer PASS: power=%.17g\n",power);
    double projection[5];
    if(vmar_geo_projection(3,1,(double[]){1,2,3},(double[]){0,0,0},(double[]){1,0,0},projection)!=VMAR_GEO_OK||projection[0]!=1||fabs(projection[4]-sqrt(13.))>1e-12)return 19;
    double jac[18];if(vmar_geo_point_jacobian(&spatial_pose,a,1,jac)!=VMAR_GEO_OK)return 20;
    printf("Installed MP-F3-D C23 consumer PASS: projection and AD Jacobian\n");
    vmar_geo_se3 chain[2]={spatial_pose,spatial_pose},total;
    chain[1].to_frame=2;chain[1].from_frame=3;
    if(vmar_geo_chain_compose(chain,2,&total)!=VMAR_GEO_OK||total.from_frame!=3)return 21;
    double je[36];if(vmar_geo_chain_jacobian(chain,2,a,je,36)!=VMAR_GEO_OK)return 22;
    printf("Installed MP-F3-E C23 consumer PASS: frame chain and Jacobian\n");
    return 0;
}

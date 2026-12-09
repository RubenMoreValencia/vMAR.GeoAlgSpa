#include <vmar_geoalgspa/geoalgspa.h>
#include <stdio.h>
#include <math.h>
int main(void){
    double x[3]={1,0,0},y[3]={0,1,0},z[3];
    if(vmar_geo_vec3_cross(x,y,z)!=VMAR_GEO_OK)return 1;
    printf("cross = [%.17g, %.17g, %.17g]\n",z[0],z[1],z[2]);
    vmar_geo_so2 r,s;
    if(vmar_geo_so2_from_angle(acos(-1.)/3,&r)!=VMAR_GEO_OK)return 2;
    if(vmar_geo_so2_compose(&r,&r,&s)!=VMAR_GEO_OK)return 3;
    if(vmar_geo_so2_apply(&s,(double[]){1,0},z)!=VMAR_GEO_OK)return 4;
    printf("rot2 = [%.17g, %.17g]\n",z[0],z[1]);
    vmar_geo_quat q;
    if(vmar_geo_quat_from_axis_angle((double[]){0,0,1},acos(-1.)/2,&q)!=VMAR_GEO_OK)return 5;
    if(vmar_geo_quat_apply(&q,x,z)!=VMAR_GEO_OK)return 6;
    printf("rot3 = [%.17g, %.17g, %.17g]\n",z[0],z[1],z[2]);
    if(fabs(z[0])>1e-14||fabs(z[1]-1)>1e-14||fabs(z[2])>1e-14)return 7;
    return 0;
}

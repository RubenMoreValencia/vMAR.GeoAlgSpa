#include <vmar_geoalgspa/geoalgspa.h>
#include <stdio.h>
int main(void){
 const double xi[6]={0,0,0.5,1,0,0};vmar_geo_se3 pose;
 if(vmar_geo_se3_exp(xi,10,20,&pose)!=VMAR_GEO_OK)return 1;
 double x[3]={1,2,3},y[3];
 if(vmar_geo_se3_apply(&pose,x,y)!=VMAR_GEO_OK)return 2;
 printf("T_10_20(1,2,3) = (%.9f, %.9f, %.9f)\n",y[0],y[1],y[2]);return 0;
}

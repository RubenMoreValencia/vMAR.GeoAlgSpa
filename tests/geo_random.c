#include <vmar_geoalgspa/geoalgspa.h>
#include <stdio.h>
#include <math.h>
#include <stdint.h>
static uint32_t seed=123456789u;
static double rnd(void){seed=1664525u*seed+1013904223u;return (seed/4294967296.0)*2-1;}
int main(void){
 double largest=0;for(int trial=0;trial<300;trial++){
    double xi[6],y[6];for(int i=0;i<6;i++)xi[i]=rnd()*(i<3?1.1:2.5);
    vmar_geo_se3 pose;if(vmar_geo_se3_exp(xi,1,2,&pose)!=VMAR_GEO_OK)return 1;
    if(vmar_geo_se3_log(&pose,y)!=VMAR_GEO_OK)return 2;
    for(int i=0;i<6;i++){double err=fabs(xi[i]-y[i]);if(err>largest)largest=err;if(err>2e-12)return 3;}
    vmar_geo_se3 inv,both;
    if(vmar_geo_se3_inverse(&pose,&inv)!=VMAR_GEO_OK)return 4;
    if(vmar_geo_se3_compose(&inv,&pose,&both)!=VMAR_GEO_OK)return 5;
    for(int k=0;k<9;k++)if(fabs(both.rotation.data[k]-(k%4==0?1.:0.))>2e-12)return 6;
 }
 printf("geo_random PASS trials=300 max_roundtrip=%.17g\n",largest);return 0;
}

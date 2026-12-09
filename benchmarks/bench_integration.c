#define _POSIX_C_SOURCE 200809L
#include <vmar_geoalgspa/integration.h>
#include <time.h>
#include <stdio.h>
static double now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return -1.;return (double)t.tv_sec+1e-9*(double)t.tv_nsec;}
int main(void){vmar_geo_se3 p[16],t;double x[3]={1,2,3},d[16*99],z[288];volatile double sink=0.;
 for(size_t i=0;i<16;i++)if(vmar_geo_se3_exp((double[]){.02,.01,-.01,.1,.2,.3},(uint32_t)i+1,(uint32_t)i+2,p+i))return 1;
 for(size_t i=0;i<16*99;i++)d[i]=(i%5)*.1;
 printf("operation,chain_length,directions,iterations,ns_per_call\n");
 size_t ns[]={1,3,8,16};for(size_t j=0;j<4;j++){size_t n=ns[j];for(int op=0;op<4;op++){size_t k=op==2?1:16;int it=op==3?100:500;double s=now();
 for(int i=0;i<it;i++){if(op==0){if(vmar_geo_chain_compose(p,n,&t))return 2;sink+=t.translation[0];}else if(op==1){if(vmar_geo_chain_jacobian(p,n,x,z,288))return 3;sink+=z[0];}else{if(vmar_geo_chain_tangents(p,n,x,k,d,k*(6*n+3),z,288))return 4;sink+=z[0];}}
 double e=now();if(e<s||s<0)return 5;printf("%s,%zu,%zu,%d,%.3f\n",op==0?"compose":op==1?"jacobian":"tangents",n,op<2?0:k,it,(e-s)*1e9/it);}}
 return sink==0.;}

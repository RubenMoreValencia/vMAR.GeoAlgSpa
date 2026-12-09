#define _POSIX_C_SOURCE 200809L
#include <vmar_geoalgspa/geoalgspa.h>
#include <time.h>
#include <stdio.h>
static double now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return -1.;return (double)t.tv_sec+1e-9*(double)t.tv_nsec;}
int main(void){
 vmar_geo_se3 t;double x[3]={1,2,3},a[3]={0,0,0},d[3]={1,2,0},dirs[144]={0},z[51];
 if(vmar_geo_se3_exp((double[]){.2,.1,-.1,1,2,3},1,2,&t))return 1;
 for(int i=0;i<144;i++)dirs[i]=(i%7)*.1;
 volatile double sink=0.;printf("operation,directions,iterations,ns_per_call\n");
 for(int op=0;op<5;op++){
  const int k[]={0,1,3,6,16};int n=op==0?20000:2000;double s=now();
  for(int j=0;j<n;j++){if(op==0){if(vmar_geo_projection(3,1,x,a,d,z))return 2;}else if(vmar_geo_point_tangents(&t,x,1,(size_t)k[op],dirs,z,51))return 3;sink+=z[0];}
  double e=now();if(e<s||s<0)return 4;printf("%s,%d,%d,%.3f\n",op==0?"project_line3":"point_tangents",k[op],n,(e-s)*1e9/n);
 }
 return sink==0.;
}

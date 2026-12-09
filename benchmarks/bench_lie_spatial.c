#define _POSIX_C_SOURCE 200809L
#include <vmar_geoalgspa/geoalgspa.h>
#include <vmar_geoalgspa/spatial.h>
#include <stdio.h>
#include <time.h>
static double now(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return -1.;return (double)t.tv_sec+1e-9*(double)t.tv_nsec;}
int main(void){const double xi[]={.2,.1,-.3,1,2,3},v[]={1,2,3,4,5,6},f[]={6,5,4,3,2,1},c[]={.2,-.1,.3},ic[]={1,0,0,0,1,0,0,0,1};vmar_geo_se3 t;double I[36],z[36];volatile double sink=0;int it=1000;
if(vmar_geo_se3_exp(xi,1,2,&t)||vmar_geo_spatial_inertia(2,c,ic,I))return 1;
const char *names[]={"se3_exp","se3_log","se3_jl","motion","force","inertia","inertia_reframe","energy","power"};puts("operation,iterations,ns_per_call,trial");
for(int k=0;k<9;k++)for(int trial=1;trial<=3;trial++){double start=now();for(int i=0;i<it;i++){vmar_geo_status s=VMAR_GEO_OK;switch(k){case 0:s=vmar_geo_se3_exp(xi,1,2,&t);z[0]=t.translation[0];break;case 1:s=vmar_geo_se3_log(&t,z);break;case 2:s=vmar_geo_lie_jacobian(VMAR_GEO_SE3,xi,6,0,z,36);break;case 3:s=vmar_geo_spatial_motion(&t,v,z);break;case 4:s=vmar_geo_spatial_force(&t,f,z);break;case 5:s=vmar_geo_spatial_inertia(2,c,ic,z);break;case 6:s=vmar_geo_spatial_inertia_reframe(&t,I,z);break;case 7:s=vmar_geo_spatial_energy(I,v,z);break;case 8:s=vmar_geo_spatial_power(v,f,z);break;}if(s)return 2;sink+=z[0];}double end=now();if(start<0||end<start)return 3;printf("%s,%d,%.3f,%d\n",names[k],it,(end-start)*1e9/it,trial);}
return sink==0.;}

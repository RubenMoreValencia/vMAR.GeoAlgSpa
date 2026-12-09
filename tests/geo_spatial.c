#include <vmar_geoalgspa/spatial.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define OK(x) do{if((x)!=VMAR_GEO_OK){fprintf(stderr,"line %d failed\n",__LINE__);return 1;}}while(0)
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line %d failed\n",__LINE__);return 1;}}while(0)
int main(void){double v[6]={1,2,3,4,5,6},f[6]={6,5,4,3,2,1},xi[6]={.2,.1,-.1,1,2,3},a[6],b[6],I[36],J[36],h[6],h2[6],q,p,e,g;vmar_geo_se3 t;
 OK(vmar_geo_se3_exp(xi,1,2,&t));OK(vmar_geo_spatial_motion(&t,v,a));OK(vmar_geo_spatial_force(&t,f,b));OK(vmar_geo_spatial_power(v,f,&p));OK(vmar_geo_spatial_power(a,b,&q));CHECK(fabs(p-q)<1e-12);
 double c[3]={.1,.2,.3},ic[9]={1,0,0,0,1,0,0,0,1};OK(vmar_geo_spatial_inertia(2,c,ic,I));OK(vmar_geo_spatial_inertia_check(I));OK(vmar_geo_spatial_inertia_reframe(&t,I,J));OK(vmar_geo_spatial_energy(I,v,&e));OK(vmar_geo_spatial_energy(J,a,&g));CHECK(fabs(e-g)<1e-11);
 OK(vmar_geo_spatial_momentum(I,v,h));OK(vmar_geo_spatial_force(&t,h,b));OK(vmar_geo_spatial_momentum(J,a,h2));for(int i=0;i<6;i++)CHECK(fabs(h2[i]-b[i])<1e-11);
 OK(vmar_geo_spatial_cross_motion(v,v,a));for(int i=0;i<6;i++)CHECK(a[i]==0);OK(vmar_geo_spatial_cross_force(v,f,b));OK(vmar_geo_spatial_power(v,b,&q));CHECK(fabs(q)<1e-12);
 double sentinel[36];memcpy(sentinel,I,sizeof I);CHECK(vmar_geo_spatial_inertia(-1,c,ic,I)==VMAR_GEO_ERR_GEOMETRY);CHECK(!memcmp(sentinel,I,sizeof I));double bad[9]={9,0,0,0,1,0,0,0,1};CHECK(vmar_geo_spatial_inertia(1,c,bad,I)==VMAR_GEO_ERR_GEOMETRY);CHECK(!memcmp(sentinel,I,sizeof I));CHECK(vmar_geo_c_eval(10,v,5,f,6,&q,1)==VMAR_GEO_ERR_CAPACITY);
 for(int op=1;op<=10;op++){size_t d[3];OK(vmar_geo_c_sizes(op,d));CHECK(d[0]>0&&d[2]>0);}puts("geo_spatial PASS");return 0;}

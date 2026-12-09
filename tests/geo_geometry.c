#include <vmar_geoalgspa/geoalgspa.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <float.h>
static int checks;
#define CHECK(x) do {++checks;if(!(x)){fprintf(stderr,"D check %d at %d: %s\n",checks,__LINE__,#x);return 1;}}while(0)
#define OK(x) CHECK((x)==VMAR_GEO_OK)
#define NEAR(a,b) CHECK(fabs((a)-(b))<=1e-11*(1+fabs((double)(b))))
int main(void){
 double z[64],a[3]={0,0,0},x[3]={1,2,3},u[3]={2,0,0},v[3]={0,1,0},b[3]={0,0,2};
 OK(vmar_geo_projection(3,1,x,a,u,z));NEAR(z[0],1);NEAR(z[1],0);NEAR(z[2],0);NEAR(z[3],.5);NEAR(z[4],sqrt(13.));
 OK(vmar_geo_projection(3,2,x,a,a,z));NEAR(z[4],sqrt(14.));
 OK(vmar_geo_projection(3,3,x,a,u,z));NEAR(z[0],0);NEAR(z[1],2);NEAR(z[2],3);NEAR(z[4],1);
 OK(vmar_geo_projection(3,1,x,a,(double[]){1e300,0,0},z));NEAR(z[0],1);CHECK(z[3]>0&&z[3]<1e-299);
 OK(vmar_geo_projection(3,1,x,a,(double[]){1e-300,0,0},z));NEAR(z[0],1);CHECK(z[3]>1e299);
 OK(vmar_geo_lines(3,a,u,b,v,z));CHECK(z[0]==4);NEAR(z[7],2);
 OK(vmar_geo_lines(3,a,u,b,u,z));CHECK(z[0]==2);NEAR(z[7],2);
 OK(vmar_geo_lines(3,a,u,a,u,z));CHECK(z[0]==3);
 OK(vmar_geo_lines(3,a,u,a,a,z));CHECK(z[0]==6);
 OK(vmar_geo_lines(3,a,u,a,(double[]){1,1e-14,0},z));CHECK(z[0]==7);
 OK(vmar_geo_lines(2,a,u,a,v,z));CHECK(z[0]==1);NEAR(z[5],0);
 OK(vmar_geo_segments2(a,u,(double[]){1,0},(double[]){3,0},z));CHECK(z[0]==5);NEAR(z[1],1);NEAR(z[3],2);
 OK(vmar_geo_segments2(a,u,(double[]){1,-1},(double[]){1,1},z));CHECK(z[0]==1);NEAR(z[1],1);NEAR(z[2],0);
 OK(vmar_geo_segments2(a,u,(double[]){3,0},(double[]){4,0},z));CHECK(z[0]==4);
 OK(vmar_geo_segments2(a,a,a,u,z));CHECK(z[0]==6);
 OK(vmar_geo_line_plane(a,(double[]){0,0,1},b,(double[]){0,0,1},z));CHECK(z[0]==1);NEAR(z[3],2);
 OK(vmar_geo_line_plane(a,u,b,(double[]){0,0,1},z));CHECK(z[0]==2);
 OK(vmar_geo_planes(a,u,b,(double[]){0,0,1},z));CHECK(z[0]==1);NEAR(z[3],2);NEAR(fabs(z[5]),1);
 OK(vmar_geo_projection_jacobian(3,1,x,a,u,z));NEAR(z[0],1);NEAR(z[4],0);NEAR(z[8],0);
 for(int i=0;i<64;i++)z[i]=123;
 CHECK(vmar_geo_projection_jacobian(3,2,a,a,u,z)==VMAR_GEO_ERR_GEOMETRY);CHECK(z[0]==123);
 CHECK(vmar_geo_projection(3,1,x,a,a,z)==VMAR_GEO_ERR_GEOMETRY);CHECK(z[0]==123);
 CHECK(vmar_geo_projection(3,1,(double[]){NAN,0,0},a,u,z)==VMAR_GEO_ERR_NONFINITE);CHECK(z[0]==123);
 CHECK(vmar_geo_d_eval(1,x,3,u,2,z,64)==VMAR_GEO_ERR_CAPACITY);CHECK(z[0]==123);
 vmar_geo_se3 t;OK(vmar_geo_se3_identity(1,&t));
 OK(vmar_geo_point_jacobian(&t,x,1,z));NEAR(z[1],3);NEAR(z[2],-2);NEAR(z[3],1);NEAR(z[6],-3);
 double d[144]={0};for(int i=0;i<16;i++)d[9*i+6]=i+1;
 OK(vmar_geo_point_tangents(&t,x,0,16,d,z,51));NEAR(z[0],1);NEAR(z[48],16);NEAR(z[49],0);
 CHECK(vmar_geo_point_tangents(&t,x,0,17,d,z,64)==VMAR_GEO_ERR_ARGUMENT);
 CHECK(vmar_geo_point_tangents(&t,x,0,16,d,z,50)==VMAR_GEO_ERR_CAPACITY);
 double r[2]={1,0},r2[2]={0,1};OK(vmar_geo_interpolate(VMAR_GEO_SO2,r,r2,.5,z));NEAR(z[0],sqrt(.5));NEAR(z[1],sqrt(.5));
 OK(vmar_geo_interpolate(VMAR_GEO_SO2,r,r2,1,z));CHECK(!memcmp(z,r2,sizeof r2));
 CHECK(vmar_geo_interpolate(VMAR_GEO_SO2,r,r2,2,z)==VMAR_GEO_ERR_GEOMETRY);
 OK(vmar_geo_segment_pair(3,a,u,(double[]){1,-1,2},(double[]){1,1,2},z));CHECK(z[0]==4);NEAR(z[7],2);NEAR(z[1],1);NEAR(z[4],1);
 OK(vmar_geo_segment_pair(2,a,u,(double[]){1,0},(double[]){3,0},z));CHECK(z[0]==5);NEAR(z[5],0);
 OK(vmar_geo_line_condition(3,u,(double[]){1,1e-14,0},z));CHECK(z[1]==1);
 vmar_geo_quat qa={1,0,0,0},qb={0,0,0,1},qr;OK(vmar_geo_quat_interpolate(&qa,&qb,.5,&qr));NEAR(qr.w,sqrt(.5));NEAR(fabs(qr.z),sqrt(.5));
 printf("MP-F3-D native checks: %d PASS\n",checks);return 0;
}

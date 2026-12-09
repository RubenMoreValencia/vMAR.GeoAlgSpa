#include <vmar_geoalgspa/geoalgspa.h>
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <fenv.h>
#include <string.h>
#include <stdint.h>
#define TEST(x) do{++checks;if(!(x)){fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x);return 1;}}while(0)
#define OK(x) do{++checks;vmar_geo_status status_=(x);if(status_!=VMAR_GEO_OK){fprintf(stderr,"FAIL %s:%d %s -> %d\n",__FILE__,__LINE__,#x,status_);return 1;}}while(0)
static int near(double a,double b,double eps){return fabs(a-b)<=eps;}
static int array_near(const double *a,const double *b,size_t n,double eps){for(size_t i=0;i<n;i++)if(!near(a[i],b[i],eps))return 0;return 1;}
int main(void){
    unsigned checks=0;const double pi=acos(-1.);double z[9],v;
    const double a2[2]={3.,4.},b2[2]={4.,-3.};
    OK(vmar_geo_vec2_unit(a2,z));TEST(array_near(z,(double[]){.6,.8},2,1e-15));
    OK(vmar_geo_vec2_wedge(a2,b2,&v));TEST(v==-25.);
    OK(vmar_geo_vec2_signed_angle(a2,b2,&v));TEST(near(v,-pi/2,1e-15));
    OK(vmar_geo_vec2_signed_angle((double[]){1,0},(double[]){-1,-0.},&v));TEST(v==pi);
    OK(vmar_geo_vec2_project(a2,(double[]){0.,1.},z));TEST(z[0]==0.&&z[1]==4.);
    double a3[3]={2,3,4},b3[3]={-1,2,0};
    OK(vmar_geo_vec3_cross(a3,b3,z));TEST(array_near(z,(double[]){-8,-4,7},3,0.));
    OK(vmar_geo_vec3_cross(b3,a3,z));TEST(array_near(z,(double[]){8,4,-7},3,0.));
    OK(vmar_geo_vec3_cross(a3,b3,a3));TEST(array_near(a3,(double[]){-8,-4,7},3,0.));
    OK(vmar_geo_vec3_angle((double[]){1,0,0},(double[]){0,1,0},&v));TEST(near(v,pi/2,1e-15));
    OK(vmar_geo_vec3_angle((double[]){1,0,0},(double[]){-1,0,0},&v));TEST(v==pi);
    OK(vmar_geo_vec3_project((double[]){1,2,3},(double[]){0,0,8},z));TEST(array_near(z,(double[]){0,0,3},3,0.));
    OK(vmar_geo_vec3_unit((double[]){DBL_MAX,DBL_MAX,DBL_MAX},z));TEST(array_near(z,(double[]){1/sqrt(3.),1/sqrt(3.),1/sqrt(3.)},3,1e-15));
    OK(vmar_geo_vec2_unit((double[]){DBL_TRUE_MIN,DBL_TRUE_MIN},z));TEST(array_near(z,(double[]){sqrt(.5),sqrt(.5)},2,1e-15));
    /* Products individually overflow, but exact reduction cancels. */
    OK(vmar_geo_vec3_cross((double[]){DBL_MAX,DBL_MAX,0},(double[]){DBL_MAX,DBL_MAX,0},z));TEST(array_near(z,(double[]){0,0,0},3,0.));
    OK(vmar_geo_vec2_wedge((double[]){DBL_MAX,DBL_MAX},(double[]){DBL_MAX,DBL_MAX},&v));TEST(v==0.);
    OK(vmar_geo_vec2_project((double[]){DBL_MAX,DBL_MAX},(double[]){1,1},z));TEST(z[0]/DBL_MAX>.99999999999999&&z[1]/DBL_MAX>.99999999999999);
    z[0]=123.;z[1]=456.;TEST(vmar_geo_vec2_unit((double[]){0,0},z)==VMAR_GEO_ERR_GEOMETRY);TEST(z[0]==123.&&z[1]==456.);
    TEST(vmar_geo_vec2_project(a2,(double[]){0,0},z)==VMAR_GEO_ERR_GEOMETRY&&z[0]==123.);
    TEST(vmar_geo_vec3_unit((double[]){1,NAN,2},z)==VMAR_GEO_ERR_NONFINITE&&z[0]==123.);
    TEST(vmar_geo_vec3_cross((double[]){DBL_MAX,0,0},(double[]){0,DBL_MAX,0},z)==VMAR_GEO_ERR_RANGE&&z[0]==123.);
    OK(vmar_geo_skew3((double[]){1,2,3},z));TEST(array_near(z,(double[]){0,-3,2,3,0,-1,-2,1,0},9,0.));
    OK(vmar_geo_unskew3(z,z));TEST(array_near(z,(double[]){1,2,3},3,0.));
    z[0]=91.;TEST(vmar_geo_unskew3((double[]){0,1,0,1,0,0,0,0,0},z)==VMAR_GEO_ERR_GEOMETRY&&z[0]==91.);
    OK(vmar_geo_tensor2_outer(a2,b2,z));TEST(array_near(z,(double[]){12,-9,16,-12},4,0.));
    OK(vmar_geo_tensor3_outer((double[]){1,2,3},(double[]){3,2,1},z));TEST(array_near(z,(double[]){3,2,1,6,4,2,9,6,3},9,0.));
    vmar_geo_so2 r,s,p,inv;
    OK(vmar_geo_so2_from_angle(pi/2,&r));OK(vmar_geo_so2_check(&r,1e-12));
    OK(vmar_geo_so2_to_angle(&r,&v));TEST(near(v,pi/2,1e-15));
    OK(vmar_geo_so2_from_angle(pi/6,&s));OK(vmar_geo_so2_compose(&r,&s,&p));OK(vmar_geo_so2_to_angle(&p,&v));TEST(near(v,2*pi/3,1e-15));
    OK(vmar_geo_so2_inverse(&p,&inv));OK(vmar_geo_so2_compose(&p,&inv,&p));TEST(near(p.c,1.,1e-15)&&near(p.s,0.,1e-15));
    OK(vmar_geo_so2_apply(&r,(double[]){2,0},z));TEST(array_near(z,(double[]){0,2},2,1e-15));
    OK(vmar_geo_so2_to_matrix(&r,z));TEST(array_near(z,(double[]){0,-1,1,0},4,1e-15));
    OK(vmar_geo_so2_from_matrix(z,&s));TEST(near(s.c,r.c,1e-15)&&near(s.s,r.s,1e-15));
    OK(vmar_geo_tensor2_reframe((double[]){2,0,0,1},&r,z));TEST(array_near(z,(double[]){1,0,0,2},4,1e-14));
    s=(vmar_geo_so2){123,456};TEST(vmar_geo_so2_from_matrix((double[]){1,0,0,-1},&s)==VMAR_GEO_ERR_GEOMETRY&&s.c==123);
    TEST(vmar_geo_so2_check(&(vmar_geo_so2){2,0},1e-9)==VMAR_GEO_ERR_GEOMETRY);
    TEST(vmar_geo_so2_check(&r,0)==VMAR_GEO_ERR_ARGUMENT);
    OK(vmar_geo_so2_to_angle(&(vmar_geo_so2){-1,-0.},&v));TEST(v==pi);
    vmar_geo_quat q={1,2,3,4},t={5,6,7,8},h,qi;
    OK(vmar_geo_quat_hamilton(&q,&t,&h));TEST(h.w==-60&&h.x==12&&h.y==30&&h.z==24);
    OK(vmar_geo_quat_hamilton(&(vmar_geo_quat){0,1,0,0},&(vmar_geo_quat){0,0,1,0},&h));TEST(h.w==0&&h.x==0&&h.y==0&&h.z==1);
    OK(vmar_geo_quat_hamilton(&(vmar_geo_quat){0,0,1,0},&(vmar_geo_quat){0,1,0,0},&h));TEST(h.z==-1);
    OK(vmar_geo_quat_conjugate(&q,&h));TEST(h.w==1&&h.x==-2&&h.y==-3&&h.z==-4);
    OK(vmar_geo_quat_inverse(&q,&qi));OK(vmar_geo_quat_hamilton(&q,&qi,&h));TEST(near(h.w,1,1e-15)&&near(h.x,0,1e-15)&&near(h.y,0,1e-15)&&near(h.z,0,1e-15));
    OK(vmar_geo_quat_hamilton(&(vmar_geo_quat){0,0,0,0},&q,&h));TEST(h.w==0&&h.x==0&&h.y==0&&h.z==0);
    OK(vmar_geo_quat_normalize(&(vmar_geo_quat){DBL_MAX,DBL_MAX,DBL_MAX,DBL_MAX},&h));TEST(h.w==.5&&h.x==.5&&h.y==.5&&h.z==.5);
    OK(vmar_geo_quat_normalize(&(vmar_geo_quat){DBL_TRUE_MIN,DBL_TRUE_MIN,DBL_TRUE_MIN,DBL_TRUE_MIN},&h));TEST(h.w==.5&&h.x==.5&&h.y==.5&&h.z==.5);
    OK(vmar_geo_quat_multiply(&(vmar_geo_quat){DBL_MAX,0,0,0},&(vmar_geo_quat){DBL_MAX,0,0,0},&h));TEST(h.w==1.&&h.x==0.);
    OK(vmar_geo_quat_normalize(&(vmar_geo_quat){-0.,-1.,0.,-0.},&h));TEST(h.w==0.&&!signbit(h.w)&&h.x==1.&&!signbit(h.z));
    h=(vmar_geo_quat){91,92,93,94};TEST(vmar_geo_quat_inverse(&(vmar_geo_quat){DBL_TRUE_MIN,0,0,0},&h)==VMAR_GEO_ERR_RANGE&&h.w==91);
    TEST(vmar_geo_quat_inverse(&(vmar_geo_quat){0,0,0,0},&h)==VMAR_GEO_ERR_GEOMETRY&&h.w==91);
    TEST(vmar_geo_quat_hamilton(&(vmar_geo_quat){DBL_MAX,0,0,0},&(vmar_geo_quat){DBL_MAX,0,0,0},&h)==VMAR_GEO_ERR_RANGE&&h.w==91);
    OK(vmar_geo_quat_from_axis_angle((double[]){0,0,3},pi/2,&q));
    vmar_geo_axis_angle aa;OK(vmar_geo_quat_to_axis_angle(&q,&aa));TEST(near(aa.axis[2],1,1e-15)&&near(aa.angle,pi/2,1e-15));
    OK(vmar_geo_quat_to_axis_angle(&(vmar_geo_quat){-1,0,0,0},&aa));TEST(aa.angle==0.&&aa.axis[0]==1.);
    OK(vmar_geo_quat_apply(&q,(double[]){1,0,0},z));TEST(array_near(z,(double[]){0,1,0},3,1e-14));
    vmar_geo_so3 m,n,o;OK(vmar_geo_quat_to_so3(&q,&m));OK(vmar_geo_so3_to_quat(&m,&h));TEST(near(q.w,h.w,1e-14)&&near(q.z,h.z,1e-14));
    OK(vmar_geo_so3_inverse(&m,&n));OK(vmar_geo_so3_compose(&m,&n,&o));TEST(array_near(o.data,(double[]){1,0,0,0,1,0,0,0,1},9,1e-14));
    OK(vmar_geo_so3_apply(&m,(double[]){0,2,0},z));TEST(array_near(z,(double[]){-2,0,0},3,1e-14));
    OK(vmar_geo_tensor3_reframe((double[]){2,0,0,0,1,0,0,0,3},&m,z));TEST(array_near(z,(double[]){1,0,0,0,2,0,0,0,3},9,1e-14));
    vmar_geo_so3_quality quality;OK(vmar_geo_so3_diagnostics(&m,&quality));TEST(quality.orthogonality_max<1e-14&&quality.determinant_error<1e-14);
    n=(vmar_geo_so3){{1,0,0,0,1,0,0,0,-1}};OK(vmar_geo_so3_diagnostics(&n,&quality));TEST(quality.determinant==-1&&quality.orthogonality_max==0&&quality.determinant_error==2);
    TEST(vmar_geo_rotation_check(&n,1e-12)==VMAR_GEO_ERR_GEOMETRY);
    /* FFI metadata, capacity, atomicity, all operations and preserved padding. */
    TEST(vmar_geo_a_abi()==10000u);size_t lens[3]={77,77,77};
    TEST(vmar_geo_a_sizes(-1,lens)==VMAR_GEO_ERR_ARGUMENT&&lens[0]==77);
    for(int op=1;op<=VMAR_GEO_A_SO3_CHECK;op++){
        OK(vmar_geo_a_sizes(op,lens));TEST(lens[0]>0&&lens[0]<=9&&lens[1]<=9&&lens[2]>0&&lens[2]<=9);
        double x[9]={0},y[9]={0},out[10];for(int k=0;k<10;k++)out[k]=777.;
        TEST(vmar_geo_a_eval(op,x,lens[0]-1,y,lens[1],out,10)==VMAR_GEO_ERR_CAPACITY&&out[0]==777.&&out[9]==777.);
        TEST(vmar_geo_a_eval(op,x,lens[0],y,lens[1],out,lens[2]-1)==VMAR_GEO_ERR_CAPACITY&&out[0]==777.);
    }
    OK(vmar_geo_a_eval(VMAR_GEO_A_HAMILTON,(double[]){0,1,0,0},4,(double[]){0,0,1,0},4,z,9));TEST(z[3]==1.);
    z[0]=55.;int op=VMAR_GEO_A_UNIT2,ac=2,bc=0,oc=9,st=-1;double x[2]={0,0};vmar_geo_a_bridge(&op,x,&ac,NULL,&bc,z,&oc,&st);TEST(st==VMAR_GEO_ERR_GEOMETRY&&z[0]==55.);
    ac=2;x[0]=3.;x[1]=4.;for(int k=0;k<9;k++)z[k]=77.;
    vmar_geo_a_bridge(&op,x,&ac,NULL,&bc,z,&oc,&st);
    TEST(st==VMAR_GEO_OK&&near(z[0],.6,1e-15)&&near(z[1],.8,1e-15)&&z[2]==77.&&z[8]==77.);
    ac=-1;z[0]=55.;vmar_geo_a_bridge(&op,x,&ac,NULL,&bc,z,&oc,&st);TEST(st==VMAR_GEO_ERR_CAPACITY&&z[0]==55.);
    int old=fegetround();TEST(fesetround(FE_DOWNWARD)==0);
    z[0]=43.;vmar_geo_status env=vmar_geo_vec2_unit(a2,z);int restored=fesetround(old);TEST(restored==0);TEST(env==VMAR_GEO_ERR_ENV&&z[0]==43.);
    printf("geo_fundamentals PASS checks=%u operations=%d\n",checks,VMAR_GEO_A_SO3_CHECK);return 0;
}

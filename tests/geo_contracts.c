#include <vmar_geoalgspa/geoalgspa.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <float.h>
#define OK(x) do {vmar_geo_status s=(x); if(s!=VMAR_GEO_OK){fprintf(stderr,"fail %s:%d st=%d\n",__FILE__,__LINE__,s);return 1;}}while(0)
#define TEST(c) do {if(!(c)){fprintf(stderr,"fail %s:%d: %s\n",__FILE__,__LINE__,#c);return 1;}}while(0)
static int near(double a,double b,double eps){return fabs(a-b)<=eps;}
int main(void){
 vmar_geo_se3 id,a,b,c,inv,re;
 OK(vmar_geo_se3_identity(4,&id));TEST(id.to_frame==4&&id.from_frame==4);
 double w[3]={.13,-.24,.6},logw[3];vmar_geo_so3 rot;vmar_geo_quat q;OK(vmar_geo_so3_exp(w,&rot));
 OK(vmar_geo_rotation_check(&rot,1e-12));OK(vmar_geo_so3_log(&rot,logw));
 for(int i=0;i<3;i++)TEST(near(w[i],logw[i],1e-12));
 OK(vmar_geo_so3_to_quat(&rot,&q));vmar_geo_so3 back;
 OK(vmar_geo_quat_to_so3(&q,&back));for(int i=0;i<9;i++)TEST(near(rot.data[i],back.data[i],1e-12));
 vmar_geo_quat bad={0},unchanged={.7,0,0,0};
 TEST(vmar_geo_quat_normalize(&bad,&unchanged)==VMAR_GEO_ERR_GEOMETRY);
 TEST(unchanged.w==.7);
 double xi[6]={.13,-.24,.6,.1,.3,-.2},backxi[6];
 OK(vmar_geo_se3_exp(xi,9,8,&a));OK(vmar_geo_se3_log(&a,backxi));
 for(int i=0;i<6;i++)TEST(near(xi[i],backxi[i],1e-11));
 OK(vmar_geo_se3_inverse(&a,&inv));TEST(inv.to_frame==8&&inv.from_frame==9);
 OK(vmar_geo_se3_compose(&a,&inv,&c));TEST(c.to_frame==9&&c.from_frame==9);
 for(int i=0;i<9;i++)TEST(near(c.rotation.data[i],i%4==0?1.:0.,1e-12));
 for(int i=0;i<3;i++)TEST(near(c.translation[i],0,1e-12));
 double p[3]={1,-4,7},pp[3],ppp[3];OK(vmar_geo_se3_apply(&a,p,pp));OK(vmar_geo_se3_apply(&inv,pp,ppp));
 for(int i=0;i<3;i++)TEST(near(p[i],ppp[i],1e-12));
 OK(vmar_geo_se3_identity(3,&b));re=b;TEST(vmar_geo_se3_compose(&a,&b,&re)==VMAR_GEO_ERR_FRAME);
 TEST(re.to_frame==3&&re.from_frame==3);
 double adj[36];OK(vmar_geo_se3_adjoint(&a,adj));
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)TEST(near(adj[(i+3)*6+j+3],a.rotation.data[i*3+j],1e-12));
 vmar_geo_so3 invalid={0};TEST(vmar_geo_rotation_check(&invalid,1e-9)==VMAR_GEO_ERR_GEOMETRY);
 double zero[3]={0,0,0};OK(vmar_geo_so3_exp(zero,&rot));
 for(int i=0;i<9;i++)TEST(near(rot.data[i],i%4==0?1.:0.,1e-14));
 /* Around pi, tests rotation rather than log-axis sign ambiguity. */
 const double pi=acos(-1.);double nearpi[3]={pi-1e-8,0,0};OK(vmar_geo_so3_exp(nearpi,&rot));
 OK(vmar_geo_so3_log(&rot,logw));OK(vmar_geo_so3_exp(logw,&back));
 for(int i=0;i<9;i++)TEST(near(rot.data[i],back.data[i],1e-8));
 /* Bridge must not touch output on error. */
 int op=4,fr[4]={1,2,3,4},st=-1;double a0[12]={0},b0[12]={0},out[36];
 for(int i=0;i<36;i++)out[i]=199;
 vmar_geo_bridge(&op,a0,b0,out,fr,&st);TEST(st==VMAR_GEO_ERR_GEOMETRY&&out[0]==199&&fr[0]==1);
 puts("geo_contracts PASS");return 0;
}

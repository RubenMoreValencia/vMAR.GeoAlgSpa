#include <vmar_geoalgspa/geoalgspa.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#include <float.h>
static unsigned checks;
#define CHECK(x) do{checks++;if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
#define OK(x) CHECK((x)==VMAR_GEO_OK)
static int near(double a,double b,double e){return isfinite(a)&&isfinite(b)&&fabs(a-b)<=e*(1+fabs(b));}
static void prod(const double *a,const double *b,size_t n,double *out){for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++){out[i*n+j]=0;for(size_t k=0;k<n;k++)out[i*n+j]+=a[i*n+k]*b[k*n+j];}}
int main(void){
    const double pi=acos(-1.0);const size_t ns[]={1,3,3,6},hs[]={2,3,3,4};
    const double xs[4][6]={{.7},{.4,-.2,.5},{.7,1,-2},{.4,-.2,.5,1,-2,.3}};
    for(int g=1;g<=4;g++){
        size_t n=ns[g-1],h=hs[g-1];const double *x=xs[g-1];double hat[16],v[6],ad[36],jl[36],jr[36],jneg[36],nx[6],zero[6]={0};
        OK(vmar_geo_lie_hat((vmar_geo_group)g,x,n,hat,h*h));OK(vmar_geo_lie_vee((vmar_geo_group)g,hat,h*h,v,n));
        for(size_t i=0;i<n;i++){CHECK(v[i]==x[i]);nx[i]=-x[i];}
        OK(vmar_geo_lie_ad((vmar_geo_group)g,x,n,ad,n*n));
        OK(vmar_geo_lie_jacobian((vmar_geo_group)g,x,n,0,jl,n*n));OK(vmar_geo_lie_jacobian((vmar_geo_group)g,x,n,1,jr,n*n));
        OK(vmar_geo_lie_jacobian((vmar_geo_group)g,nx,n,0,jneg,n*n));
        for(size_t i=0;i<n*n;i++)CHECK(jr[i]==jneg[i]);
        OK(vmar_geo_lie_jacobian((vmar_geo_group)g,zero,n,0,jneg,n*n));
        for(size_t i=0;i<n*n;i++)CHECK(jneg[i]==(i%(n+1)==0?1.:0.));
        /* ad_x x = 0 and the matrix commutator identity. */
        for(size_t i=0;i<n;i++){double t=0;for(size_t k=0;k<n;k++)t+=ad[i*n+k]*x[k];CHECK(near(t,0,1e-14));}
        double y[6],hy[16],xy[16],yx[16],bracket[6],expected[6];for(size_t i=0;i<n;i++)y[i]=(double)(i+1)*.31;
        OK(vmar_geo_lie_hat((vmar_geo_group)g,y,n,hy,h*h));prod(hat,hy,h,xy);prod(hy,hat,h,yx);
        for(size_t i=0;i<h*h;i++)xy[i]-=yx[i];
        OK(vmar_geo_lie_vee((vmar_geo_group)g,xy,h*h,bracket,n));
        for(size_t i=0;i<n;i++){expected[i]=0;for(size_t k=0;k<n;k++)expected[i]+=ad[i*n+k]*y[k];CHECK(near(bracket[i],expected[i],1e-14));}
        /* Capacity, nonfinite, wrong algebra and output atomicity. */
        double sentinel[36];for(size_t i=0;i<36;i++)sentinel[i]=1234.;
        CHECK(vmar_geo_lie_hat((vmar_geo_group)g,x,n,sentinel,h*h-1)==VMAR_GEO_ERR_CAPACITY);
        CHECK(sentinel[0]==1234.);hat[0]=1;CHECK(vmar_geo_lie_vee((vmar_geo_group)g,hat,h*h,sentinel,n)==VMAR_GEO_ERR_GEOMETRY);CHECK(sentinel[0]==1234.);
        nx[0]=NAN;CHECK(vmar_geo_lie_ad((vmar_geo_group)g,nx,n,sentinel,n*n)==VMAR_GEO_ERR_NONFINITE);CHECK(sentinel[0]==1234.);
        CHECK(vmar_geo_lie_jacobian((vmar_geo_group)g,x,n,2,sentinel,n*n)==VMAR_GEO_ERR_ARGUMENT);CHECK(sentinel[0]==1234.);
        memset(nx,0,sizeof nx);nx[0]=2*pi+.1;CHECK(vmar_geo_lie_jacobian((vmar_geo_group)g,nx,n,0,sentinel,n*n)==VMAR_GEO_ERR_RANGE);CHECK(sentinel[0]==1234.);
        nx[0]=2*pi;OK(vmar_geo_lie_jacobian((vmar_geo_group)g,nx,n,0,jneg,n*n));
        if(g==2||g==4)CHECK(fabs(jneg[n+1])<1e-14);
    }
    /* SE2: analytic action, inverse, composition, pure translation, pi. */
    vmar_geo_se2 a,b,c,inv,saved,id;double x[3]={pi/2,1,0},v[3],pt[2]={1,0},out[2];
    OK(vmar_geo_se2_exp(x,10,20,&a));CHECK(near(a.translation[0],2/pi,1e-14));CHECK(near(a.translation[1],2/pi,1e-14));
    OK(vmar_geo_se2_log(&a,v));for(size_t i=0;i<3;i++)CHECK(near(v[i],x[i],1e-14));
    OK(vmar_geo_se2_inverse(&a,&inv));CHECK(inv.to_frame==20&&inv.from_frame==10);
    OK(vmar_geo_se2_compose(&a,&inv,&c));CHECK(c.to_frame==10&&c.from_frame==10);CHECK(near(c.rotation.c,1,1e-14)&&near(c.translation[0],0,1e-14)&&near(c.translation[1],0,1e-14));
    OK(vmar_geo_se2_apply(&a,pt,out));OK(vmar_geo_se2_apply(&inv,out,out));CHECK(near(out[0],1,1e-14)&&near(out[1],0,1e-14));
    OK(vmar_geo_se2_identity(99,&id));saved=id;CHECK(vmar_geo_se2_compose(&a,&id,&saved)==VMAR_GEO_ERR_FRAME);CHECK(memcmp(&saved,&id,sizeof id)==0);
    CHECK(vmar_geo_se2_exp(x,0,1,&saved)==VMAR_GEO_ERR_FRAME);CHECK(memcmp(&saved,&id,sizeof id)==0);
    x[0]=0;x[1]=3;x[2]=-4;OK(vmar_geo_se2_exp(x,1,2,&b));CHECK(b.translation[0]==3&&b.translation[1]==-4);double adj[9];OK(vmar_geo_se2_adjoint(&b,adj));CHECK(adj[3]==-4&&adj[6]==-3);
    x[0]=pi;OK(vmar_geo_se2_exp(x,1,2,&b));OK(vmar_geo_se2_log(&b,v));OK(vmar_geo_se2_exp(v,1,2,&c));CHECK(near(b.rotation.c,c.rotation.c,1e-14)&&near(b.translation[1],c.translation[1],1e-14));
    /* Test B FFI all shapes plus invalid capacities, frames and output padding. */
    CHECK(vmar_geo_b_abi()==10000);for(int op=1;op<=40;op++){size_t sz[3];OK(vmar_geo_b_sizes(op,sz));CHECK(sz[0]>0&&sz[2]>0&&sz[2]<=36);}
    double flat[40],frames[2]={4294967295.,1.};for(int i=0;i<40;i++)flat[i]=987.;
    OK(vmar_geo_b_eval(VMAR_GEO_B_SE2_EXP,x,3,frames,2,flat,40));CHECK(flat[4]==frames[0]&&flat[5]==1&&flat[6]==987.);
    frames[0]=1.5;CHECK(vmar_geo_b_eval(VMAR_GEO_B_SE2_EXP,x,3,frames,2,flat,40)==VMAR_GEO_ERR_FRAME);CHECK(flat[4]==4294967295.);
    CHECK(vmar_geo_b_eval(VMAR_GEO_B_SE2_EXP,x,2,frames,2,flat,40)==VMAR_GEO_ERR_CAPACITY);CHECK(flat[4]==4294967295.);
    printf("geo_lie PASS checks=%u groups=4 ffi_operations=40\n",checks);return 0;
}

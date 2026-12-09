/* F06/F10: independent 16-factor chain reference and preparatory consumer.
 * No model of a robot: the test supplies two scalar parameter directions. */
#include <vmar_geoalgspa/integration.h>
#include <vmar_numalg/numalg.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static int checks;
#define CK(c) do { ++checks; if(!(c)){fprintf(stderr,"F10 failure at line %d\n",__LINE__);return 1;} } while(0)
#define OK(c) CK((c)==VMAR_GEO_OK)
static void mm(const double a[16],const double b[16],double z[16]){double t[16]={0};for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++)t[4*i+j]+=a[4*i+k]*b[4*k+j];memcpy(z,t,sizeof t);}
static void hmat(const vmar_geo_se3 *p,double H[16]){memset(H,0,16*sizeof(double));for(int i=0;i<3;i++){for(int j=0;j<3;j++)H[4*i+j]=p->rotation.data[3*i+j];H[4*i+3]=p->translation[i];}H[15]=1;}
static void zpose(double q,size_t i,vmar_geo_se3 *p){double c=cos(q),s=sin(q);*p=(vmar_geo_se3){.rotation={{c,-s,0,s,c,0,0,0,1}},.translation={.05,.02,.03},.to_frame=(uint32_t)i+1,.from_frame=(uint32_t)i+2};}
static void reference(size_t n,double q0,double q1,double y[3]){double H[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};for(size_t i=0;i<n;i++){vmar_geo_se3 p;double B[16];zpose((i+1)*.07+(i%2?q1:q0),i,&p);hmat(&p,B);mm(H,B,H);}for(int i=0;i<3;i++)y[i]=H[4*i]+2*H[4*i+1]+3*H[4*i+2]+H[4*i+3];}
int main(void){vmar_geo_se3 poses[16],total;double J[3*96],B[96*2]={0},Jq[6],work[6],x[3]={1,2,3},y[3],ref[3],dirs[2*99]={0},z[9];
for(size_t n=1;n<=16;n++){for(size_t i=0;i<n;i++)zpose((i+1)*.07,i,poses+i);
 OK(vmar_geo_chain_compose(poses,n,&total));CK(total.to_frame==1&&total.from_frame==n+1);OK(vmar_geo_se3_apply(&total,x,y));reference(n,0,0,ref);for(int j=0;j<3;j++)CK(fabs(y[j]-ref[j])<3e-13);
 OK(vmar_geo_chain_jacobian(poses,n,x,J,3*6*n));memset(B,0,sizeof B);memset(dirs,0,sizeof dirs);for(size_t i=0;i<n;i++){B[(6*i+2)*2+i%2]=1;dirs[(i%2)*(6*n+3)+6*i+2]=1;}
 /* J_geom B: algebraic consumer, no duplicated geometry. */
 CK(vmar_na_gemm((vmar_na_mat){J,3,6*n,6*n,1,3*6*n},(vmar_na_mat){B,6*n,2,2,1,12*n},(vmar_na_mat_mut){Jq,3,2,2,1,6},(vmar_na_workspace){work,6})==VMAR_NA_OK);
 OK(vmar_geo_chain_tangents(poses,n,x,2,dirs,2*(6*n+3),z,9));for(int k=0;k<2;k++){double plus[3],minus[3],h=1e-5;reference(n,k==0?h:0,k==1?h:0,plus);reference(n,k==0?-h:0,k==1?-h:0,minus);for(int j=0;j<3;j++){CK(fabs(Jq[2*j+k]-z[3+3*k+j])<5e-13);CK(fabs(Jq[2*j+k]-(plus[j]-minus[j])/(2*h))<2e-7);}}
 }
 puts("F06/F10: 16 chain lengths, homogeneous product, J_geom B, AD and centered finite differences");printf("F06/F10 %d checks PASS\n",checks);return 0;}

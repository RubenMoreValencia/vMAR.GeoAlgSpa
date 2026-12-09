#include <vmar_geoalgspa/integration.h>
#include <math.h>
#include <stdio.h>
int main(int argc,char **argv){
 if(argc!=2)return 1;
 FILE *f=fopen(argv[1],"r");if(!f)return 2;
 int id;size_t ac,bc,oc,d[3],n=0;double a[126],b[126],ref[80],out[80];
 while(fscanf(f,"%d %zu %zu %zu",&id,&ac,&bc,&oc)==4){
  if(ac>126||bc>126||oc>80||vmar_geo_e_sizes(id,d)||ac!=d[0]||bc!=d[1]||oc!=d[2])return 3;
  for(size_t i=0;i<ac;i++)if(fscanf(f,"%lf",a+i)!=1)return 4;
  for(size_t i=0;i<bc;i++)if(fscanf(f,"%lf",b+i)!=1)return 4;
  for(size_t i=0;i<oc;i++)if(fscanf(f,"%lf",ref+i)!=1)return 4;
  if(vmar_geo_e_eval(id,a,ac,b,bc,out,oc))return 5;
  for(size_t i=0;i<oc;i++)if(!isfinite(out[i])||fabs(out[i]-ref[i])>1e-12*(1+fabs(ref[i])))return 6;
  n++;
 }
 fclose(f);printf("E19 shared fixture: %zu/7 PASS\n",n);return n!=7;
}

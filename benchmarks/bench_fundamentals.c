#include <vmar_geoalgspa/geoalgspa.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
/* Nominal CPU microbenchmark. Same inputs, Release, no ctypes or Python. */
static int cmp(const void *a,const void *b){double x=*(const double *)a,y=*(const double *)b;return (x>y)-(x<y);}
int main(void){
    const int repeats=5,iterations=20000;
    const char *names[]={"unit3","cross3","so2_compose","hamilton","quat_compose","reframe3","so3_diagnostics"};
    const double a[3]={1.1,-2.2,3.3},b[3]={.75,-.2,.45};
    const double T[9]={1,2,3,4,5,6,7,8,9};
    const vmar_geo_quat q={1.1,-.2,.3,.45},p={.5,.6,.2,-.7};
    vmar_geo_so3 r;vmar_geo_so2 r2,s2;vmar_geo_quat qq;vmar_geo_so3_quality quality;
    if(vmar_geo_quat_to_so3(&q,&r)!=VMAR_GEO_OK||vmar_geo_so2_from_angle(.7,&r2)!=VMAR_GEO_OK||vmar_geo_so2_from_angle(-.3,&s2)!=VMAR_GEO_OK)return 1;
    puts("operation,iterations,repeats,min_ns_cpu,median_ns_cpu,max_ns_cpu,checksum");
    for(int op=0;op<7;op++){
        double timings[5],checksum=0.;
        for(int repeat=0;repeat<repeats;repeat++){
            clock_t start=clock();if(start==(clock_t)-1)return 2;
            double z[9],value;vmar_geo_so2 rr;vmar_geo_status st=VMAR_GEO_OK;
            for(int i=0;i<iterations;i++){
                switch(op){
                case 0:st=vmar_geo_vec3_unit(a,z);value=z[0];break;
                case 1:st=vmar_geo_vec3_cross(a,b,z);value=z[0];break;
                case 2:st=vmar_geo_so2_compose(&r2,&s2,&rr);value=rr.c;break;
                case 3:st=vmar_geo_quat_hamilton(&q,&p,&qq);value=qq.w;break;
                case 4:st=vmar_geo_quat_multiply(&q,&p,&qq);value=qq.w;break;
                case 5:st=vmar_geo_tensor3_reframe(T,&r,z);value=z[0];break;
                default:st=vmar_geo_so3_diagnostics(&r,&quality);value=quality.determinant;break;
                }
                if(st!=VMAR_GEO_OK)return 3;
                checksum+=value;
            }
            clock_t end=clock();if(end==(clock_t)-1)return 4;
            timings[repeat]=1e9*((double)(end-start)/CLOCKS_PER_SEC)/iterations;
        }
        qsort(timings,repeats,sizeof(double),cmp);
        printf("%s,%d,%d,%.3f,%.3f,%.3f,%.17g\n",names[op],iterations,repeats,timings[0],timings[2],timings[4],checksum);
    }
    return 0;
}

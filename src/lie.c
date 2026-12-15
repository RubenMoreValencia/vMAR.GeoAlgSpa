#include "geo_internal.h"
/* Stable sinc and (1-cos(theta))/theta without subtractive cancellation. */
static void planar_coeff(double t,double *a,double *b){
    if(fabs(t)<1e-4){double q=t*t;*a=1-q/6+q*q/120;*b=t*(.5-q/24+q*q/720);}
    else{double h=sin(t/2);*a=sin(t)/t;*b=2*h*(h/t);}
}
static vmar_geo_status valid2(const vmar_geo_se2 *p){
    if(!p)return VMAR_GEO_ERR_ARGUMENT;
    if(!p->to_frame||!p->from_frame)return VMAR_GEO_ERR_FRAME;
    if(!finite_arr(p->translation,2))return VMAR_GEO_ERR_NONFINITE;
    return vmar_geo_so2_check(&p->rotation,1e-9);
}
static vmar_geo_status planar_mv(double a,double b,const double *x,double *z){
    const double m[4]={a,-b,b,a};return geo_mv(m,x,2,z);
}
vmar_geo_status vmar_geo_se2_identity(uint32_t frame,vmar_geo_se2 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    if(!frame)return VMAR_GEO_ERR_FRAME;
    GTRY(geo_env());vmar_geo_se2 z={{1,0},{0,0},frame,frame};*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se2_compose(const vmar_geo_se2 *a,const vmar_geo_se2 *b,vmar_geo_se2 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(valid2(a));GTRY(valid2(b));if(a->from_frame!=b->to_frame)return VMAR_GEO_ERR_FRAME;
    vmar_geo_se2 z={0};z.to_frame=a->to_frame;z.from_frame=b->from_frame;
    GTRY(vmar_geo_so2_compose(&a->rotation,&b->rotation,&z.rotation));
    GTRY(vmar_geo_so2_apply(&a->rotation,b->translation,z.translation));
    for(size_t i=0;i<2;i++)z.translation[i]+=a->translation[i];
    if(!finite_arr(z.translation,2))return VMAR_GEO_ERR_RANGE;
    *out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se2_inverse(const vmar_geo_se2 *a,vmar_geo_se2 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(valid2(a));vmar_geo_se2 z={0};z.to_frame=a->from_frame;z.from_frame=a->to_frame;
    GTRY(vmar_geo_so2_inverse(&a->rotation,&z.rotation));GTRY(vmar_geo_so2_apply(&z.rotation,a->translation,z.translation));
    z.translation[0]=-z.translation[0];z.translation[1]=-z.translation[1];*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se2_apply(const vmar_geo_se2 *a,const double point[2],double out[2]){
    if(!point||!out)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(valid2(a));double z[2];GTRY(vmar_geo_so2_apply(&a->rotation,point,z));
    z[0]+=a->translation[0];z[1]+=a->translation[1];if(!finite_arr(z,2))return VMAR_GEO_ERR_RANGE;
    memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se2_exp(const double x[3],uint32_t to,uint32_t from,vmar_geo_se2 *out){
    if(!x||!out)return VMAR_GEO_ERR_ARGUMENT;
    if(!to||!from)return VMAR_GEO_ERR_FRAME;
    if(!finite_arr(x,3))return VMAR_GEO_ERR_NONFINITE;
    vmar_geo_se2 z={0};z.to_frame=to;z.from_frame=from;GTRY(vmar_geo_so2_from_angle(x[0],&z.rotation));
    double a,b;planar_coeff(x[0],&a,&b);GTRY(planar_mv(a,b,x+1,z.translation));*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se2_log(const vmar_geo_se2 *p,double out[3]){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(valid2(p));double z[3],a,b;GTRY(vmar_geo_so2_to_angle(&p->rotation,z));planar_coeff(z[0],&a,&b);
    double d=a*a+b*b;GTRY(planar_mv(a/d,-b/d,p->translation,z+1));memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_se2_adjoint(const vmar_geo_se2 *p,double out[9]){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(valid2(p));double c=p->rotation.c,s=p->rotation.s;
    double z[9]={1,0,0,p->translation[1],c,-s,-p->translation[0],s,c};memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so2_adjoint(const vmar_geo_so2 *r,double *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(vmar_geo_so2_check(r,1e-9));*out=1;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so3_adjoint(const vmar_geo_so3 *r,double out[9]){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(vmar_geo_rotation_check(r,1e-9));double z[9];memcpy(z,r->data,sizeof z);memcpy(out,z,sizeof z);return VMAR_GEO_OK;
}
static size_t dim(vmar_geo_group g){switch(g){case VMAR_GEO_SO2:return 1;case VMAR_GEO_SO3:case VMAR_GEO_SE2:return 3;case VMAR_GEO_SE3:return 6;default:return 0;}}
static size_t hdim(vmar_geo_group g){switch(g){case VMAR_GEO_SO2:return 2;case VMAR_GEO_SO3:case VMAR_GEO_SE2:return 3;case VMAR_GEO_SE3:return 4;default:return 0;}}
static vmar_geo_status shapes(vmar_geo_group g,const double *x,size_t xc,double *out,size_t oc,size_t in,size_t need){
    if(!dim(g)||!x||!out)return VMAR_GEO_ERR_ARGUMENT;
    if(xc!=in||oc<need)return VMAR_GEO_ERR_CAPACITY;
    if(!finite_arr(x,xc))return VMAR_GEO_ERR_NONFINITE;
    return geo_env();
}
vmar_geo_status vmar_geo_lie_hat(vmar_geo_group g,const double *x,size_t xc,double *out,size_t oc){
    size_t n=dim(g),h=hdim(g);GTRY(shapes(g,x,xc,out,oc,n,h*h));double z[16]={0};
    if(g==VMAR_GEO_SO2||g==VMAR_GEO_SE2){z[1]=-x[0];z[h]=x[0];if(h==3){z[2]=x[1];z[5]=x[2];}}
    else{double k[9];GTRY(vmar_geo_skew3(x,k));for(size_t i=0;i<3;i++)for(size_t j=0;j<3;j++)z[i*h+j]=k[i*3+j];if(h==4)for(size_t i=0;i<3;i++)z[i*h+3]=x[i+3];}
    memcpy(out,z,h*h*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_lie_vee(vmar_geo_group g,const double *x,size_t xc,double *out,size_t oc){
    size_t n=dim(g),h=hdim(g);GTRY(shapes(g,x,xc,out,oc,h*h,n));double z[6]={0},ref[16];
    if(g==VMAR_GEO_SO2||g==VMAR_GEO_SE2){z[0]=x[h];if(h==3){z[1]=x[2];z[2]=x[5];}}
    else{z[0]=x[2*h+1];z[1]=x[2];z[2]=x[h];if(h==4)for(size_t i=0;i<3;i++)z[i+3]=x[i*h+3];}
    GTRY(vmar_geo_lie_hat(g,z,n,ref,h*h));for(size_t i=0;i<h*h;i++)if(x[i]!=ref[i])return VMAR_GEO_ERR_GEOMETRY;
    memcpy(out,z,n*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_lie_ad(vmar_geo_group g,const double *x,size_t xc,double *out,size_t oc){
    size_t n=dim(g);GTRY(shapes(g,x,xc,out,oc,n,n*n));double z[36]={0};
    if(g==VMAR_GEO_SO3){GTRY(vmar_geo_skew3(x,z));}
    else if(g==VMAR_GEO_SE2){z[3]=x[2];z[5]=-x[0];z[6]=-x[1];z[7]=x[0];}
    else if(g==VMAR_GEO_SE3){double k[9],v[9];GTRY(vmar_geo_skew3(x,k));GTRY(vmar_geo_skew3(x+3,v));for(size_t i=0;i<3;i++)for(size_t j=0;j<3;j++){z[i*6+j]=k[i*3+j];z[(i+3)*6+j]=v[i*3+j];z[(i+3)*6+j+3]=k[i*3+j];}}
    memcpy(out,z,n*n*sizeof(double));return VMAR_GEO_OK;
}
static vmar_geo_status matmul(const double *a,const double *b,size_t n,double *out){
    double ws[36];NTRY(vmar_na_gemm(nm(a,n,n),nm(b,n,n),nmm(out,n,n),(vmar_na_workspace){ws,36}));return VMAR_GEO_OK;
}
/* phi1(A) = sum A^k/(k+1)!; scale angular part <= .5, 20 terms,
   E=I+A*phi1(A), then phi1(2A)=(I+E)phi1(A)/2, E<-E^2.
   Translation appears only linearly in ad powers for SE(2/3). */
vmar_geo_status vmar_geo_lie_jacobian(vmar_geo_group g,const double *x,size_t xc,int right,double *out,size_t oc){
    size_t n=dim(g),nn=n*n;GTRY(shapes(g,x,xc,out,oc,n,nn));if(right!=0&&right!=1)return VMAR_GEO_ERR_ARGUMENT;
    double theta;if(g==VMAR_GEO_SO3||g==VMAR_GEO_SE3){GTRY(length(x,3,&theta));}else theta=fabs(x[0]);
    if(theta>2*acos(-1.0))return VMAR_GEO_ERR_RANGE;
    double a[36],j[36]={0},term[36]={0},tmp[36],e[36],v[36];GTRY(vmar_geo_lie_ad(g,x,n,a,nn));
    int scale=0;while(theta>.5){theta*=.5;scale++;}
    double factor=ldexp(right?-1.0:1.0,-scale);for(size_t i=0;i<nn;i++)a[i]*=factor;
    for(size_t i=0;i<n;i++)j[i*n+i]=term[i*n+i]=1;
    for(int k=1;k<=20;k++){
        GTRY(matmul(term,a,n,tmp));for(size_t i=0;i<nn;i++){term[i]=tmp[i]/(k+1);j[i]+=term[i];}
        if(!finite_arr(j,nn))return VMAR_GEO_ERR_RANGE;
    }
    if(scale){GTRY(matmul(a,j,n,e));for(size_t i=0;i<n;i++)e[i*n+i]+=1;
      for(int k=0;k<scale;k++){
        for(size_t i=0;i<nn;i++)v[i]=.5*e[i];for(size_t i=0;i<n;i++)v[i*n+i]+=.5;
        GTRY(matmul(v,j,n,tmp));memcpy(j,tmp,nn*sizeof(double));
        if(k+1<scale){GTRY(matmul(e,e,n,tmp));memcpy(e,tmp,nn*sizeof(double));}
      }
    }
    if(!finite_arr(j,nn))return VMAR_GEO_ERR_RANGE;
    memcpy(out,j,nn*sizeof(double));return VMAR_GEO_OK;
}

vmar_geo_status vmar_geo_lie_jacobian_h_workspace(vmar_geo_group g,
    size_t *matrix_doubles,size_t *workspace_doubles,size_t *index_entries){
    if(!matrix_doubles||!workspace_doubles||!index_entries)return VMAR_GEO_ERR_ARGUMENT;
    size_t n=dim(g);if(!n)return VMAR_GEO_ERR_ARGUMENT;
    size_t sizes[4];NTRY(vmar_nah_layout(VMAR_NAH_EXPM,2*n,2*n,sizes));
    if(sizes[1]>SIZE_MAX-sizes[2])return VMAR_GEO_ERR_CAPACITY;
    *matrix_doubles=n*n;
    *workspace_doubles=sizes[1]+sizes[2];
    *index_entries=sizes[3];
    return VMAR_GEO_OK;
}

vmar_geo_status vmar_geo_lie_jacobian_h(vmar_geo_group g,const double *x,size_t xc,
    int right,double *out,size_t oc,double *workspace,size_t workspace_capacity,
    size_t *index_workspace,size_t index_capacity,size_t iteration_budget){
    size_t n=dim(g),nn=n*n;
    if(!workspace||!index_workspace)return VMAR_GEO_ERR_ARGUMENT;
    GTRY(shapes(g,x,xc,out,oc,n,nn));
    if(right!=0&&right!=1)return VMAR_GEO_ERR_ARGUMENT;
    if(!iteration_budget||iteration_budget==SIZE_MAX)return VMAR_GEO_ERR_ARGUMENT;
    double theta;
    if(g==VMAR_GEO_SO3||g==VMAR_GEO_SE3)GTRY(length(x,3,&theta));
    else theta=fabs(x[0]);
    if(theta>2*acos(-1.0))return VMAR_GEO_ERR_RANGE;
    size_t sizes[4],required_matrix,required_workspace,required_indices;
    GTRY(vmar_geo_lie_jacobian_h_workspace(g,&required_matrix,&required_workspace,&required_indices));
    (void)required_matrix;
    if(workspace_capacity<required_workspace||index_capacity<required_indices)
        return VMAR_GEO_ERR_CAPACITY;

    size_t block_n=2*n,block_d=block_n*block_n;
    NTRY(vmar_nah_layout(VMAR_NAH_EXPM,block_n,block_n,sizes));
    double ad[36],block[144]={0},jacobian[36];
    GTRY(vmar_geo_lie_ad(g,x,xc,ad,nn));
    for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++)
        block[i*block_n+j]=right?-ad[i*n+j]:ad[i*n+j];
    for(size_t i=0;i<n;i++)block[i*block_n+n+i]=1.0;

    double *staged=workspace;
    vmar_na_work work={{workspace+sizes[1],sizes[2]},index_workspace,sizes[3]};
    NTRY(vmar_nah_run(VMAR_NAH_EXPM,block_n,block_n,iteration_budget,
        block,block_d,staged,sizes[1],work));
    for(size_t i=0;i<n;i++)for(size_t j=0;j<n;j++)
        jacobian[i*n+j]=staged[i*block_n+n+j];
    if(!finite_arr(jacobian,nn))return VMAR_GEO_ERR_RANGE;
    memcpy(out,jacobian,nn*sizeof(double));
    return VMAR_GEO_OK;
}

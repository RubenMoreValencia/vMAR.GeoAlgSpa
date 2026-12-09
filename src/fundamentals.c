#include "geo_internal.h"

/* Fixed dimension geometry: no allocation; reusable arithmetic goes through
 * NumAlg. Local staging is deliberate to preserve atomicity and exact alias. */
static const double rot_tol=1e-9;
static int valid_epsilon(double eps){return isfinite(eps)&&eps>0.&&eps<=1e-4;}
static vmar_geo_status unit(const double *a,size_t n,double *out){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;
    if(!finite_arr(a,n))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());
    double scale=geo_maxabs(a,n),z[4],norm;
    if(scale==0.)return VMAR_GEO_ERR_GEOMETRY;
    for(size_t i=0;i<n;i++)z[i]=a[i]/scale;
    GTRY(length(z,n,&norm));
    if(!(norm>=1.&&norm<=2.000000000000001))return VMAR_GEO_ERR_NUMALG;
    for(size_t i=0;i<n;i++)z[i]/=norm;
    memcpy(out,z,n*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_vec2_unit(const double a[2],double out[2]){return unit(a,2,out);}
vmar_geo_status vmar_geo_vec3_unit(const double a[3],double out[3]){return unit(a,3,out);}
vmar_geo_status vmar_geo_vec2_wedge(const double a[2],const double b[2],double *out){
    if(!a||!b||!out)return VMAR_GEO_ERR_ARGUMENT;
    if(!finite_arr(a,2)||!finite_arr(b,2))return VMAR_GEO_ERR_NONFINITE;
    double coeff[2]={b[1],-b[0]},z;GTRY(geo_dot(a,coeff,2,&z));*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_vec3_cross(const double a[3],const double b[3],double out[3]){
    if(!a||!b||!out)return VMAR_GEO_ERR_ARGUMENT;
    if(!finite_arr(a,3)||!finite_arr(b,3))return VMAR_GEO_ERR_NONFINITE;
    double z[3];
    for(size_t i=0;i<3;i++){
        size_t j=(i+1)%3,k=(i+2)%3;
        const double u[2]={a[j],a[k]},v[2]={b[k],-b[j]};
        GTRY(geo_dot(u,v,2,z+i));
    }
    memcpy(out,z,sizeof(z));return VMAR_GEO_OK;
}
static double principal_angle(double s,double c){
    double angle=atan2(s,c),pi=acos(-1.);
    return angle<=-pi?pi:(angle==0.?0.:angle);
}
vmar_geo_status vmar_geo_vec2_signed_angle(const double a[2],const double b[2],double *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    double u[2],v[2],d,w;
    GTRY(unit(a,2,u));GTRY(unit(b,2,v));GTRY(geo_dot(u,v,2,&d));GTRY(vmar_geo_vec2_wedge(u,v,&w));
    *out=principal_angle(w,d);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_vec3_angle(const double a[3],const double b[3],double *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;
    double u[3],v[3],z[3],d,n;
    GTRY(unit(a,3,u));GTRY(unit(b,3,v));GTRY(geo_dot(u,v,3,&d));GTRY(vmar_geo_vec3_cross(u,v,z));GTRY(length(z,3,&n));
    *out=atan2(n,d);return VMAR_GEO_OK;
}
/* Product of three finite factors, separating exponents when a projection
 * scalar itself is outside binary64 but the requested components may fit. */
static double product3(double a,double b,double c){
    if(a==0.||b==0.||c==0.)return 0.;
    int ea,eb,ec;double ma=frexp(a,&ea),mb=frexp(b,&eb),mc=frexp(c,&ec);
    return scalbn((ma*mb)*mc,ea+eb+ec);
}
static vmar_geo_status project(const double *a,const double *direction,size_t n,double *out){
    if(!a||!direction||!out)return VMAR_GEO_ERR_ARGUMENT;
    if(!finite_arr(a,n))return VMAR_GEO_ERR_NONFINITE;
    double u[3],z[3],d;GTRY(unit(direction,n,u));
    vmar_geo_status status=geo_dot(a,u,n,&d);
    if(status==VMAR_GEO_OK){for(size_t i=0;i<n;i++)z[i]=d*u[i];}
    else if(status==VMAR_GEO_ERR_RANGE){
        double s=geo_maxabs(a,n),x[3];if(s==0.)return VMAR_GEO_ERR_NUMALG;
        for(size_t i=0;i<n;i++)x[i]=a[i]/s;
        GTRY(geo_dot(x,u,n,&d));for(size_t i=0;i<n;i++)z[i]=product3(d,u[i],s);
    }else return status;
    if(!finite_arr(z,n))return VMAR_GEO_ERR_RANGE;
    memcpy(out,z,n*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_vec2_project(const double a[2],const double direction[2],double out[2]){return project(a,direction,2,out);}
vmar_geo_status vmar_geo_vec3_project(const double a[3],const double direction[3],double out[3]){return project(a,direction,3,out);}
vmar_geo_status vmar_geo_skew3(const double a[3],double out[9]){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(a,3))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());const double z[9]={0.,-a[2],a[1],a[2],0.,-a[0],-a[1],a[0],0.};
    memcpy(out,z,sizeof(z));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_unskew3(const double a[9],double out[3]){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(a,9))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());if(a[0]!=0.||a[4]!=0.||a[8]!=0.||a[1]!=-a[3]||a[2]!=-a[6]||a[5]!=-a[7])return VMAR_GEO_ERR_GEOMETRY;
    const double z[3]={a[7],a[2],a[3]};memcpy(out,z,sizeof(z));return VMAR_GEO_OK;
}
static vmar_geo_status outer(const double *a,const double *b,size_t n,double *out){
    if(!a||!b||!out)return VMAR_GEO_ERR_ARGUMENT;
    double z[9];GTRY(geo_outer(a,b,n,z));memcpy(out,z,n*n*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_tensor2_outer(const double a[2],const double b[2],double out[4]){return outer(a,b,2,out);}
vmar_geo_status vmar_geo_tensor3_outer(const double a[3],const double b[3],double out[9]){return outer(a,b,3,out);}
static vmar_geo_status reframe(const double *a,const double *r,size_t n,double *out){
    if(!a||!r||!out)return VMAR_GEO_ERR_ARGUMENT;
    double rt[9],tmp[9],z[9];GTRY(geo_transpose(r,n,rt));GTRY(geo_mm(r,a,n,tmp));GTRY(geo_mm(tmp,rt,n,z));
    memcpy(out,z,n*n*sizeof(double));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_tensor2_reframe(const double a[4],const vmar_geo_so2 *r,double out[4]){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;double m[4];GTRY(vmar_geo_so2_to_matrix(r,m));return reframe(a,m,2,out);
}
vmar_geo_status vmar_geo_tensor3_reframe(const double a[9],const vmar_geo_so3 *r,double out[9]){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_rotation_check(r,rot_tol));return reframe(a,r->data,3,out);
}

/* Complex scalar multiplication in the actual NumAlg 1.2.0 structured API.
 * Use 1x1 GEMM in the complex context j^2=-1, not a second complex engine. */
static vmar_geo_status complex_mul(const double a[2],const double b[2],double out[2]){
    const int32_t req[6]={VMAR_AD_GEMM,1,1,1,-1,1};size_t sizes[5];double ws[2],z[2];
    NTRY(vmar_na_ad_layout(req,sizes));
    if(sizes[0]!=2||sizes[1]!=2||sizes[2]!=2||sizes[3]>2||sizes[4]!=0)return VMAR_GEO_ERR_NUMALG;
    NTRY(vmar_na_ad_run(req,a,2,b,2,z,2,(vmar_na_work){{ws,2},NULL,0}));
    memcpy(out,z,sizeof(z));return VMAR_GEO_OK;
}
static vmar_geo_status so2_unit(const double a[2],vmar_geo_so2 *out){
    double z[2];GTRY(unit(a,2,z));*out=(vmar_geo_so2){z[0],z[1]};return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so2_check(const vmar_geo_so2 *r,double epsilon){
    if(!r||!valid_epsilon(epsilon))return VMAR_GEO_ERR_ARGUMENT;
    const double a[2]={r->c,r->s};if(!finite_arr(a,2))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());if(geo_maxabs(a,2)>1.+epsilon)return VMAR_GEO_ERR_GEOMETRY;
    double n;GTRY(geo_dot(a,a,2,&n));return fabs(n-1.)<=epsilon?VMAR_GEO_OK:VMAR_GEO_ERR_GEOMETRY;
}
vmar_geo_status vmar_geo_so2_from_angle(double angle,vmar_geo_so2 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;if(!isfinite(angle))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());const double a[2]={cos(angle),sin(angle)};return so2_unit(a,out);
}
vmar_geo_status vmar_geo_so2_to_angle(const vmar_geo_so2 *r,double *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_so2_check(r,rot_tol));*out=principal_angle(r->s,r->c);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so2_compose(const vmar_geo_so2 *a,const vmar_geo_so2 *b,vmar_geo_so2 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_so2_check(a,rot_tol));GTRY(vmar_geo_so2_check(b,rot_tol));
    const double x[2]={a->c,a->s},y[2]={b->c,b->s};double z[2];GTRY(complex_mul(x,y,z));return so2_unit(z,out);
}
vmar_geo_status vmar_geo_so2_inverse(const vmar_geo_so2 *r,vmar_geo_so2 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_so2_check(r,rot_tol));const vmar_geo_so2 z={r->c,-r->s};*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so2_apply(const vmar_geo_so2 *r,const double a[2],double out[2]){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_so2_check(r,rot_tol));const double z[2]={r->c,r->s};return complex_mul(z,a,out);
}
vmar_geo_status vmar_geo_so2_to_matrix(const vmar_geo_so2 *r,double out[4]){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_so2_check(r,rot_tol));const double z[4]={r->c,-r->s,r->s,r->c};memcpy(out,z,sizeof(z));return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so2_from_matrix(const double a[4],vmar_geo_so2 *out){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(a,4))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());if(geo_maxabs(a,4)>1.+rot_tol||fabs(a[0]-a[3])>rot_tol||fabs(a[1]+a[2])>rot_tol)return VMAR_GEO_ERR_GEOMETRY;
    /* Validate the entire input, not just its first column. */
    double at[4],gram[4];GTRY(geo_transpose(a,2,at));GTRY(geo_mm(at,a,2,gram));
    for(size_t i=0;i<4;i++)if(fabs(gram[i]-(i%3==0?1.:0.))>rot_tol)return VMAR_GEO_ERR_GEOMETRY;
    double det;const double row[2]={a[0],a[1]},coeff[2]={a[3],-a[2]};GTRY(geo_dot(row,coeff,2,&det));
    if(fabs(det-1.)>rot_tol)return VMAR_GEO_ERR_GEOMETRY;
    const double z[2]={.5*a[0]+.5*a[3],.5*a[2]-.5*a[1]};return so2_unit(z,out);
}

static void quat_array(const vmar_geo_quat *q,double z[4]){z[0]=q->w;z[1]=q->x;z[2]=q->y;z[3]=q->z;}
static vmar_geo_quat array_quat(const double z[4]){return (vmar_geo_quat){z[0],z[1],z[2],z[3]};}
static void canonical(double z[4]){
    int flip=0;for(size_t i=0;i<4;i++)if(z[i]!=0.){flip=z[i]<0.;break;}
    for(size_t i=0;i<4;i++){if(flip)z[i]=-z[i];if(z[i]==0.)z[i]=0.;}
}
vmar_geo_status vmar_geo_quat_normalize(const vmar_geo_quat *q,vmar_geo_quat *out){
    if(!q||!out)return VMAR_GEO_ERR_ARGUMENT;double x[4],z[4];quat_array(q,x);GTRY(unit(x,4,z));canonical(z);*out=array_quat(z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_quat_hamilton(const vmar_geo_quat *a,const vmar_geo_quat *b,vmar_geo_quat *out){
    if(!a||!b||!out)return VMAR_GEO_ERR_ARGUMENT;
    double x[4],y[4],z[4];quat_array(a,x);quat_array(b,y);if(!finite_arr(x,4)||!finite_arr(y,4))return VMAR_GEO_ERR_NONFINITE;
    const double m[4][4]={{y[0],-y[1],-y[2],-y[3]},{y[1],y[0],y[3],-y[2]},
                         {y[2],-y[3],y[0],y[1]},{y[3],y[2],-y[1],y[0]}};
    for(size_t i=0;i<4;i++)GTRY(geo_dot(x,m[i],4,z+i));*out=array_quat(z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_quat_multiply(const vmar_geo_quat *a,const vmar_geo_quat *b,vmar_geo_quat *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;vmar_geo_quat x,y,z;GTRY(vmar_geo_quat_normalize(a,&x));GTRY(vmar_geo_quat_normalize(b,&y));
    GTRY(vmar_geo_quat_hamilton(&x,&y,&z));return vmar_geo_quat_normalize(&z,out);
}
vmar_geo_status vmar_geo_quat_conjugate(const vmar_geo_quat *q,vmar_geo_quat *out){
    if(!q||!out)return VMAR_GEO_ERR_ARGUMENT;double x[4];quat_array(q,x);if(!finite_arr(x,4))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());const vmar_geo_quat z={q->w,-q->x,-q->y,-q->z};*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_quat_inverse(const vmar_geo_quat *q,vmar_geo_quat *out){
    if(!q||!out)return VMAR_GEO_ERR_ARGUMENT;double x[4],d,z[4];quat_array(q,x);if(!finite_arr(x,4))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());double s=geo_maxabs(x,4);if(s==0.)return VMAR_GEO_ERR_GEOMETRY;for(size_t i=0;i<4;i++)x[i]/=s;
    GTRY(geo_dot(x,x,4,&d));for(size_t i=0;i<4;i++)z[i]=((i==0?x[i]:-x[i])/d)/s;
    if(!finite_arr(z,4))return VMAR_GEO_ERR_RANGE;*out=array_quat(z);return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_quat_from_axis_angle(const double axis[3],double angle,vmar_geo_quat *out){
    if(!axis||!out)return VMAR_GEO_ERR_ARGUMENT;if(!isfinite(angle))return VMAR_GEO_ERR_NONFINITE;
    double u[3];GTRY(unit(axis,3,u));double half=angle/2.,s=sin(half);const vmar_geo_quat q={cos(half),s*u[0],s*u[1],s*u[2]};
    return vmar_geo_quat_normalize(&q,out);
}
vmar_geo_status vmar_geo_quat_to_axis_angle(const vmar_geo_quat *q,vmar_geo_axis_angle *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;vmar_geo_quat r;GTRY(vmar_geo_quat_normalize(q,&r));
    const double v[3]={r.x,r.y,r.z};double n;GTRY(length(v,3,&n));
    vmar_geo_axis_angle z={{1.,0.,0.},0.};
    if(n!=0.){GTRY(unit(v,3,z.axis));z.angle=2.*atan2(n,r.w);}
    *out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_quat_apply(const vmar_geo_quat *q,const double a[3],double out[3]){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;vmar_geo_so3 r;GTRY(vmar_geo_quat_to_so3(q,&r));return vmar_geo_so3_apply(&r,a,out);
}

vmar_geo_status vmar_geo_so3_diagnostics(const vmar_geo_so3 *r,vmar_geo_so3_quality *out){
    if(!r||!out)return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(r->data,9))return VMAR_GEO_ERR_NONFINITE;
    double rt[9],gram[9],c[3],det;GTRY(geo_transpose(r->data,3,rt));GTRY(mm3(rt,r->data,gram));
    GTRY(vmar_geo_vec3_cross(r->data+3,r->data+6,c));GTRY(geo_dot(r->data,c,3,&det));
    vmar_geo_so3_quality z={0.,det,fabs(det-1.)};
    for(size_t i=0;i<9;i++)z.orthogonality_max=fmax(z.orthogonality_max,fabs(gram[i]-(i%4==0?1.:0.)));
    if(!isfinite(z.determinant_error))return VMAR_GEO_ERR_RANGE;*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_rotation_check(const vmar_geo_so3 *r,double epsilon){
    if(!r||!valid_epsilon(epsilon))return VMAR_GEO_ERR_ARGUMENT;if(!finite_arr(r->data,9))return VMAR_GEO_ERR_NONFINITE;
    GTRY(geo_env());if(geo_maxabs(r->data,9)>1.+epsilon)return VMAR_GEO_ERR_GEOMETRY;
    vmar_geo_so3_quality q;GTRY(vmar_geo_so3_diagnostics(r,&q));return (q.orthogonality_max<=epsilon&&q.determinant_error<=epsilon)?VMAR_GEO_OK:VMAR_GEO_ERR_GEOMETRY;
}
vmar_geo_status vmar_geo_so3_compose(const vmar_geo_so3 *a,const vmar_geo_so3 *b,vmar_geo_so3 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_rotation_check(a,rot_tol));GTRY(vmar_geo_rotation_check(b,rot_tol));
    vmar_geo_so3 z;GTRY(mm3(a->data,b->data,z.data));GTRY(vmar_geo_rotation_check(&z,rot_tol));*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so3_inverse(const vmar_geo_so3 *r,vmar_geo_so3 *out){
    if(!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_rotation_check(r,rot_tol));vmar_geo_so3 z;GTRY(geo_transpose(r->data,3,z.data));
    GTRY(vmar_geo_rotation_check(&z,rot_tol));*out=z;return VMAR_GEO_OK;
}
vmar_geo_status vmar_geo_so3_apply(const vmar_geo_so3 *r,const double a[3],double out[3]){
    if(!a||!out)return VMAR_GEO_ERR_ARGUMENT;GTRY(vmar_geo_rotation_check(r,rot_tol));double z[3];GTRY(mv3(r->data,a,z));memcpy(out,z,sizeof(z));return VMAR_GEO_OK;
}

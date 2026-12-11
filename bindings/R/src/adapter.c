#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
#include <stdint.h>
typedef void (*old_bridge)(int*,double*,double*,double*,int*,int*);
typedef void (*bridge)(int*,double*,int*,double*,int*,double*,int*,int*);
static old_bridge legacy;
static bridge a_bridge,b_bridge,c_bridge,d_bridge,e_bridge,f_bridge;
static SEXP geo_bind_d(SEXP p,SEXP abi){
 if(TYPEOF(p)!=EXTPTRSXP||TYPEOF(abi)!=EXTPTRSXP) Rf_error("Invalid D symbols");
 bridge x=(bridge)R_ExternalPtrAddrFn(p);
 uint32_t (*f)(void)=(uint32_t(*)(void))R_ExternalPtrAddrFn(abi);
 if(!x||!f||f()!=10000) Rf_error("Incompatible D ABI");
 d_bridge=x;return R_NilValue;
}
static SEXP geo_bind_e(SEXP p,SEXP abi){
 if(TYPEOF(p)!=EXTPTRSXP||TYPEOF(abi)!=EXTPTRSXP) Rf_error("Invalid E symbols");
 bridge x=(bridge)R_ExternalPtrAddrFn(p);
 uint32_t (*f)(void)=(uint32_t(*)(void))R_ExternalPtrAddrFn(abi);
 if(!x||!f||f()!=10000) Rf_error("Incompatible E ABI");
 e_bridge=x;return R_NilValue;
}
static SEXP geo_bind_f(SEXP p,SEXP abi){
 if(TYPEOF(p)!=EXTPTRSXP||TYPEOF(abi)!=EXTPTRSXP) Rf_error("Invalid F symbols");
 bridge x=(bridge)R_ExternalPtrAddrFn(p);
 uint32_t (*f)(void)=(uint32_t(*)(void))R_ExternalPtrAddrFn(abi);
 if(!x||!f||f()!=10000) Rf_error("Incompatible F ABI");
 f_bridge=x;return R_NilValue;
}
static SEXP geo_bind(SEXP p,SEXP a,SEXP b,SEXP c,SEXP abi_a,SEXP abi_b,SEXP abi_c){
    if(TYPEOF(p)!=EXTPTRSXP||TYPEOF(a)!=EXTPTRSXP||TYPEOF(b)!=EXTPTRSXP||TYPEOF(c)!=EXTPTRSXP) Rf_error("Invalid native symbols");
    old_bridge x=(old_bridge)R_ExternalPtrAddrFn(p);
    bridge y=(bridge)R_ExternalPtrAddrFn(a),z=(bridge)R_ExternalPtrAddrFn(b),w=(bridge)R_ExternalPtrAddrFn(c);
    if(!x||!y||!z||!w) Rf_error("Null native symbols");
    if(TYPEOF(abi_a)!=EXTPTRSXP||TYPEOF(abi_b)!=EXTPTRSXP||TYPEOF(abi_c)!=EXTPTRSXP) Rf_error("Invalid ABI symbols");
    uint32_t (*aa)(void)=(uint32_t(*)(void))R_ExternalPtrAddrFn(abi_a);
    uint32_t (*bb)(void)=(uint32_t(*)(void))R_ExternalPtrAddrFn(abi_b);
    int32_t (*cc)(void)=(int32_t(*)(void))R_ExternalPtrAddrFn(abi_c);
    if(!aa||!bb||!cc||aa()!=10000||bb()!=10000||cc()!=10000)Rf_error("Incompatible native ABI");
    legacy=x;a_bridge=y;b_bridge=z;c_bridge=w;return R_NilValue;
}
static void geo_legacy(int *op,double *a,double *b,double *out,int *frames,int *status){if(!legacy)Rf_error("Motor not bound");legacy(op,a,b,out,frames,status);}
#define WRAP(name,ptr) static void name(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status){if(!ptr)Rf_error("Motor not bound");ptr(op,a,ac,b,bc,out,oc,status);}
WRAP(geo_a,a_bridge)
WRAP(geo_b,b_bridge)
WRAP(geo_c,c_bridge)
WRAP(geo_d,d_bridge)
WRAP(geo_e,e_bridge)
WRAP(geo_f,f_bridge)
static const R_NativePrimitiveArgType legacy_types[]={INTSXP,REALSXP,REALSXP,REALSXP,INTSXP,INTSXP};
static const R_NativePrimitiveArgType bridge_types[]={INTSXP,REALSXP,INTSXP,REALSXP,INTSXP,REALSXP,INTSXP,INTSXP};
static const R_CMethodDef c_methods[]={
 {"geo_legacy",(DL_FUNC)&geo_legacy,6,(R_NativePrimitiveArgType*)legacy_types},
 {"geo_a",(DL_FUNC)&geo_a,8,(R_NativePrimitiveArgType*)bridge_types},
 {"geo_b",(DL_FUNC)&geo_b,8,(R_NativePrimitiveArgType*)bridge_types},
 {"geo_c",(DL_FUNC)&geo_c,8,(R_NativePrimitiveArgType*)bridge_types},
 {"geo_d",(DL_FUNC)&geo_d,8,(R_NativePrimitiveArgType*)bridge_types},
 {"geo_e",(DL_FUNC)&geo_e,8,(R_NativePrimitiveArgType*)bridge_types},
 {"geo_f",(DL_FUNC)&geo_f,8,(R_NativePrimitiveArgType*)bridge_types},
 {NULL,NULL,0,NULL}};
static const R_CallMethodDef call_methods[]={{"geo_bind",(DL_FUNC)&geo_bind,7},{"geo_bind_d",(DL_FUNC)&geo_bind_d,2},{"geo_bind_e",(DL_FUNC)&geo_bind_e,2},{"geo_bind_f",(DL_FUNC)&geo_bind_f,2},{NULL,NULL,0}};
void attribute_visible R_init_vmar_geoalgspa(DllInfo *dll){R_registerRoutines(dll,c_methods,call_methods,NULL,NULL);R_useDynamicSymbols(dll,FALSE);R_forceSymbols(dll,TRUE);}

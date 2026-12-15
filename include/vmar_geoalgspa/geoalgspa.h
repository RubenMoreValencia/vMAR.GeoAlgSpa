#ifndef VMAR_GEOALGSPA_H
#define VMAR_GEOALGSPA_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
/* vMAR.GeoAlgSpa 1.2.0; NumAlg 1.3.0 Lie-Jacobian integration, native ABI epoch 0 retained. binary64, row-major, column vectors.
   T_AB maps coordinates from frame B to frame A; all frame ids are nonzero.
   SO3 active right-handed rotations, quaternion scalar-first [w,x,y,z].
   Twist [w_x,w_y,w_z,v_x,v_y,v_z], spatial ordering (angular first).
   Output is atomic. Exact in-place aliasing accepted; no dynamic memory. */
typedef enum {
    VMAR_GEO_OK=0, VMAR_GEO_ERR_ARGUMENT=1,
    VMAR_GEO_ERR_NONFINITE=2, VMAR_GEO_ERR_FRAME=3,
    VMAR_GEO_ERR_GEOMETRY=4, VMAR_GEO_ERR_NUMALG=5,
    VMAR_GEO_ERR_RANGE=6, VMAR_GEO_ERR_ENV=7, VMAR_GEO_ERR_CAPACITY=8
} vmar_geo_status;
typedef struct { double data[9]; } vmar_geo_so3;
typedef struct { double w,x,y,z; } vmar_geo_quat;
/* SO(2) unit complex number c+i*s. No sign canonicalization. */
typedef struct { double c,s; } vmar_geo_so2;
typedef struct { double axis[3]; double angle; } vmar_geo_axis_angle;
typedef struct { double orthogonality_max, determinant, determinant_error; } vmar_geo_so3_quality;
typedef struct {
    vmar_geo_so3 rotation;
    double translation[3];
    uint32_t to_frame, from_frame;
} vmar_geo_se3;
/* Only finite unit rotations; epsilon: 0 < epsilon <= 1e-4. */
vmar_geo_status vmar_geo_rotation_check(const vmar_geo_so3 *r, double epsilon);
vmar_geo_status vmar_geo_quat_normalize(const vmar_geo_quat *q, vmar_geo_quat *out);
vmar_geo_status vmar_geo_quat_multiply(const vmar_geo_quat *a,const vmar_geo_quat *b,vmar_geo_quat *out);
vmar_geo_status vmar_geo_quat_to_so3(const vmar_geo_quat *q,vmar_geo_so3 *out);
vmar_geo_status vmar_geo_so3_to_quat(const vmar_geo_so3 *r,vmar_geo_quat *out);
vmar_geo_status vmar_geo_so3_exp(const double omega[3],vmar_geo_so3 *out);
vmar_geo_status vmar_geo_so3_log(const vmar_geo_so3 *r,double omega[3]);
vmar_geo_status vmar_geo_se3_identity(uint32_t frame,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_se3_compose(const vmar_geo_se3 *a,const vmar_geo_se3 *b,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_se3_inverse(const vmar_geo_se3 *a,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_se3_apply(const vmar_geo_se3 *a,const double point[3],double out[3]);
vmar_geo_status vmar_geo_se3_exp(const double xi[6],uint32_t to_frame,uint32_t from_frame,vmar_geo_se3 *out);
vmar_geo_status vmar_geo_se3_log(const vmar_geo_se3 *pose,double xi[6]);
vmar_geo_status vmar_geo_se3_adjoint(const vmar_geo_se3 *pose,double out[36]);
/* MP-F3-A: fixed 2D/3D geometrical operations. All inputs finite; outputs
   staged and unchanged on error. Caller provides valid, aligned buffers of
   exactly the indicated logical shape (or larger). Exact input/output alias
   is supported; arbitrary partial overlap not a contractual guarantee.
   Unit and projection require nonzero direction; zero input vector for
   projection is accepted. Angles in radians. */
vmar_geo_status vmar_geo_vec2_unit(const double a[2],double out[2]);
vmar_geo_status vmar_geo_vec3_unit(const double a[3],double out[3]);
vmar_geo_status vmar_geo_vec2_wedge(const double a[2],const double b[2],double *out);
vmar_geo_status vmar_geo_vec2_signed_angle(const double a[2],const double b[2],double *out);
vmar_geo_status vmar_geo_vec3_cross(const double a[3],const double b[3],double out[3]);
vmar_geo_status vmar_geo_vec3_angle(const double a[3],const double b[3],double *out);
vmar_geo_status vmar_geo_vec2_project(const double a[2],const double direction[2],double out[2]);
vmar_geo_status vmar_geo_vec3_project(const double a[3],const double direction[3],double out[3]);
vmar_geo_status vmar_geo_skew3(const double a[3],double out[9]);
/* Exact antisymmetry required (signed zeros compare equal). */
vmar_geo_status vmar_geo_unskew3(const double a[9],double out[3]);
vmar_geo_status vmar_geo_tensor2_outer(const double a[2],const double b[2],double out[4]);
vmar_geo_status vmar_geo_tensor3_outer(const double a[3],const double b[3],double out[9]);
/* Tensor re-expression T_A = R_AB T_B R_AB^T in orthonormal frames. */
vmar_geo_status vmar_geo_tensor2_reframe(const double a[4],const vmar_geo_so2 *r,double out[4]);
vmar_geo_status vmar_geo_tensor3_reframe(const double a[9],const vmar_geo_so3 *r,double out[9]);
/* Unit complex rotations; validate norm-squared residual using epsilon in (0,1e-4]. */
vmar_geo_status vmar_geo_so2_check(const vmar_geo_so2 *r,double epsilon);
vmar_geo_status vmar_geo_so2_from_angle(double angle,vmar_geo_so2 *out);
vmar_geo_status vmar_geo_so2_to_angle(const vmar_geo_so2 *r,double *out);
vmar_geo_status vmar_geo_so2_compose(const vmar_geo_so2 *a,const vmar_geo_so2 *b,vmar_geo_so2 *out);
vmar_geo_status vmar_geo_so2_inverse(const vmar_geo_so2 *r,vmar_geo_so2 *out);
vmar_geo_status vmar_geo_so2_apply(const vmar_geo_so2 *r,const double a[2],double out[2]);
vmar_geo_status vmar_geo_so2_to_matrix(const vmar_geo_so2 *r,double out[4]);
vmar_geo_status vmar_geo_so2_from_matrix(const double a[4],vmar_geo_so2 *out);
/* Algebraic Hamilton product (not normalized), conjugate and inverse.
   Legacy quat_multiply remains composition of orientations (unit canonical). */
vmar_geo_status vmar_geo_quat_hamilton(const vmar_geo_quat *a,const vmar_geo_quat *b,vmar_geo_quat *out);
vmar_geo_status vmar_geo_quat_conjugate(const vmar_geo_quat *q,vmar_geo_quat *out);
vmar_geo_status vmar_geo_quat_inverse(const vmar_geo_quat *q,vmar_geo_quat *out);
vmar_geo_status vmar_geo_quat_from_axis_angle(const double axis[3],double angle,vmar_geo_quat *out);
vmar_geo_status vmar_geo_quat_to_axis_angle(const vmar_geo_quat *q,vmar_geo_axis_angle *out);
vmar_geo_status vmar_geo_quat_apply(const vmar_geo_quat *q,const double a[3],double out[3]);
vmar_geo_status vmar_geo_so3_compose(const vmar_geo_so3 *a,const vmar_geo_so3 *b,vmar_geo_so3 *out);
vmar_geo_status vmar_geo_so3_inverse(const vmar_geo_so3 *r,vmar_geo_so3 *out);
vmar_geo_status vmar_geo_so3_apply(const vmar_geo_so3 *r,const double a[3],double out[3]);
/* Computes residual, det and det error even for an invalid finite candidate,
   unless the requested intermediate/result is outside binary64. */
vmar_geo_status vmar_geo_so3_diagnostics(const vmar_geo_so3 *r,vmar_geo_so3_quality *out);
/* MP-F3-A flat-array interface. IDs and sizes in docs/API.md and enum below.
   a and b lengths must equal the logical sizes; out capacity at least the
   requested size. b may be NULL iff bc=0. Only logical output entries written.
   No public C struct crosses this boundary. Protocol 1 preserved in release 1.0.0. */
typedef enum {
 VMAR_GEO_A_UNIT2=1, VMAR_GEO_A_UNIT3, VMAR_GEO_A_WEDGE2, VMAR_GEO_A_ANGLE2,
 VMAR_GEO_A_CROSS3, VMAR_GEO_A_ANGLE3, VMAR_GEO_A_PROJECT2, VMAR_GEO_A_PROJECT3,
 VMAR_GEO_A_SKEW3, VMAR_GEO_A_UNSKEW3, VMAR_GEO_A_OUTER2, VMAR_GEO_A_OUTER3,
 VMAR_GEO_A_REFRAME2, VMAR_GEO_A_REFRAME3, VMAR_GEO_A_SO2_FROM_ANGLE,
 VMAR_GEO_A_SO2_TO_ANGLE, VMAR_GEO_A_SO2_COMPOSE, VMAR_GEO_A_SO2_INVERSE,
 VMAR_GEO_A_SO2_APPLY, VMAR_GEO_A_SO2_TO_MATRIX, VMAR_GEO_A_SO2_FROM_MATRIX,
 VMAR_GEO_A_HAMILTON, VMAR_GEO_A_QUAT_CONJ, VMAR_GEO_A_QUAT_INVERSE,
 VMAR_GEO_A_QUAT_FROM_AXIS_ANGLE, VMAR_GEO_A_QUAT_TO_AXIS_ANGLE, VMAR_GEO_A_QUAT_APPLY,
 VMAR_GEO_A_SO3_COMPOSE, VMAR_GEO_A_SO3_INVERSE, VMAR_GEO_A_SO3_APPLY,
 VMAR_GEO_A_SO3_DIAGNOSTICS, VMAR_GEO_A_QUAT_NORMALIZE, VMAR_GEO_A_QUAT_COMPOSE,
 VMAR_GEO_A_QUAT_TO_SO3, VMAR_GEO_A_SO3_TO_QUAT, VMAR_GEO_A_SO2_CHECK,
 VMAR_GEO_A_SO3_CHECK
} vmar_geo_a_operation;
uint32_t vmar_geo_a_abi(void); /* protocol 1: 10000 */
vmar_geo_status vmar_geo_a_sizes(int32_t op,size_t counts[3]);
vmar_geo_status vmar_geo_a_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc);
/* R .C adapter to the same flat-array interface, counts in doubles. */
void vmar_geo_a_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status);
/* Legacy experimental R .C and Python ctypes FFI: op 1-12; input buffers allocated by caller:
   a >= 12, b >= 12 doubles; out >= 36 doubles; frames >= 4 int32.
   frames=[a_to,a_from,b_to,b_from], output frames modified on success only.
   Operations: 1 q_norm 2 q_mul 3 so3_exp 4 so3_log 5 pose_compose
   6 pose_inverse 7 pose_apply 8 pose_exp 9 pose_log 10 pose_adjoint
   11 quat_to_so3 12 so3_to_quat. No writes on error.
   IMPORTANT: bridge expects buffers of those declared capacities even for short ops. */
void vmar_geo_bridge(int *op,double *a,double *b,double *out,int *frames,int *status);
/* MP-F3-B: SE(2), Lie algebras and left/right Jacobians.
   SE2 twist [theta,vx,vy]; SE3 twist [wx,wy,wz,vx,vy,vz].
   Flat matrices are row-major. Nonzero frame IDs, T_AB maps B to A.
   Hat/vee require exact Lie structure. Jacobians: angular norm <= 2*pi;
   at 2*pi Jacobian may be singular; no inverse is promised.
   Outputs staged; error leaves output unchanged; exact alias allowed. */
typedef struct { vmar_geo_so2 rotation; double translation[2]; uint32_t to_frame,from_frame; } vmar_geo_se2;
typedef enum { VMAR_GEO_SO2=1, VMAR_GEO_SO3=2, VMAR_GEO_SE2=3, VMAR_GEO_SE3=4 } vmar_geo_group;
vmar_geo_status vmar_geo_se2_identity(uint32_t frame,vmar_geo_se2 *out);
vmar_geo_status vmar_geo_se2_compose(const vmar_geo_se2 *a,const vmar_geo_se2 *b,vmar_geo_se2 *out);
vmar_geo_status vmar_geo_se2_inverse(const vmar_geo_se2 *a,vmar_geo_se2 *out);
vmar_geo_status vmar_geo_se2_apply(const vmar_geo_se2 *a,const double point[2],double out[2]);
vmar_geo_status vmar_geo_se2_exp(const double xi[3],uint32_t to_frame,uint32_t from_frame,vmar_geo_se2 *out);
vmar_geo_status vmar_geo_se2_log(const vmar_geo_se2 *pose,double xi[3]);
vmar_geo_status vmar_geo_se2_adjoint(const vmar_geo_se2 *pose,double out[9]);
vmar_geo_status vmar_geo_so2_adjoint(const vmar_geo_so2 *r,double *out);
vmar_geo_status vmar_geo_so3_adjoint(const vmar_geo_so3 *r,double out[9]);
/* Group-dependent dimensions: tangent 1/3/3/6; hat matrix 2/3/3/4 square.
   Capacities in doubles; input count exact, output capacity >= required. */
vmar_geo_status vmar_geo_lie_hat(vmar_geo_group g,const double *x,size_t xc,double *out,size_t oc);
vmar_geo_status vmar_geo_lie_vee(vmar_geo_group g,const double *x,size_t xc,double *out,size_t oc);
vmar_geo_status vmar_geo_lie_ad(vmar_geo_group g,const double *x,size_t xc,double *out,size_t oc);
/* right=0 left, right=1 right; other values rejected. */
vmar_geo_status vmar_geo_lie_jacobian(vmar_geo_group g,const double *x,size_t xc,int right,double *out,size_t oc);
/* NA-H integration: evaluate phi1(±ad_x) from NumAlg 1.3.0 matrix exp.
   The workspace query returns matrix output doubles, total double scratch
   (staged NumAlg output + real work), and index entries. Caller owns all
   buffers; no heap allocation. Existing B operations remain unchanged. */
vmar_geo_status vmar_geo_lie_jacobian_h_workspace(vmar_geo_group g,
    size_t *matrix_doubles,size_t *workspace_doubles,size_t *index_entries);
vmar_geo_status vmar_geo_lie_jacobian_h(vmar_geo_group g,const double *x,size_t xc,
    int right,double *out,size_t oc,double *workspace,size_t workspace_capacity,
    size_t *index_workspace,size_t index_capacity,size_t iteration_budget);
/* Independent additive G bridge; ABI 10000. Integer bridges support R .C. */
uint32_t vmar_geo_h_abi(void);
void vmar_geo_lie_jacobian_h_workspace_bridge(int *group,int *matrix_doubles,
    int *workspace_doubles,int *status);
void vmar_geo_lie_jacobian_h_bridge(int *group,double *x,int *xc,int *right,
    double *out,int *oc,double *workspace,int *workspace_capacity,
    int *iteration_budget,int *status);
/* B FFI poses: SE2=[c,s,px,py,to,from], SE3=[R(row-major),p,to,from].
   Frame IDs are exactly representable positive uint32 values in double slots.
   exp takes [to,from] as second input, identity takes [frame]. */
typedef enum {
 VMAR_GEO_B_SO2_HAT=1,
 VMAR_GEO_B_SO2_VEE=2,
 VMAR_GEO_B_SO3_HAT=3,
 VMAR_GEO_B_SO3_VEE=4,
 VMAR_GEO_B_SE2_HAT=5,
 VMAR_GEO_B_SE2_VEE=6,
 VMAR_GEO_B_SE3_HAT=7,
 VMAR_GEO_B_SE3_VEE=8,
 VMAR_GEO_B_SO2_EXP=9,
 VMAR_GEO_B_SO2_LOG=10,
 VMAR_GEO_B_SO3_EXP=11,
 VMAR_GEO_B_SO3_LOG=12,
 VMAR_GEO_B_SE2_EXP=13,
 VMAR_GEO_B_SE2_LOG=14,
 VMAR_GEO_B_SE2_IDENTITY=15,
 VMAR_GEO_B_SE2_COMPOSE=16,
 VMAR_GEO_B_SE2_INVERSE=17,
 VMAR_GEO_B_SE2_APPLY=18,
 VMAR_GEO_B_SE2_ADJOINT=19,
 VMAR_GEO_B_SE3_EXP=20,
 VMAR_GEO_B_SE3_LOG=21,
 VMAR_GEO_B_SE3_IDENTITY=22,
 VMAR_GEO_B_SE3_COMPOSE=23,
 VMAR_GEO_B_SE3_INVERSE=24,
 VMAR_GEO_B_SE3_APPLY=25,
 VMAR_GEO_B_SE3_ADJOINT=26,
 VMAR_GEO_B_SO2_ADJOINT=27,
 VMAR_GEO_B_SO3_ADJOINT=28,
 VMAR_GEO_B_SO2_AD=29,
 VMAR_GEO_B_SO3_AD=30,
 VMAR_GEO_B_SE2_AD=31,
 VMAR_GEO_B_SE3_AD=32,
 VMAR_GEO_B_SO2_JL=33,
 VMAR_GEO_B_SO2_JR=34,
 VMAR_GEO_B_SO3_JL=35,
 VMAR_GEO_B_SO3_JR=36,
 VMAR_GEO_B_SE2_JL=37,
 VMAR_GEO_B_SE2_JR=38,
 VMAR_GEO_B_SE3_JL=39,
 VMAR_GEO_B_SE3_JR=40
} vmar_geo_b_operation;
uint32_t vmar_geo_b_abi(void);
vmar_geo_status vmar_geo_b_sizes(int32_t op,size_t counts[3]);
vmar_geo_status vmar_geo_b_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc);
void vmar_geo_b_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status);
/* MP-F5 preparation: task-space pose error and differential of the SE(3) log.
   Error is log(reference^{-1} actual), in the reference source frame. Both
   poses must have identical source and destination frame IDs. For dlog,
   right=0 maps left-trivialized perturbations with J_l(xi)^{-1}; right=1
   maps right-trivialized perturbations with J_r(xi)^{-1}. The principal
   chart accepts angular norm < pi; dlog rejects the pi branch cut and values
   outside the principal chart. Outputs are staged and unchanged on error. */
vmar_geo_status vmar_geo_se3_pose_error(const vmar_geo_se3 *reference,const vmar_geo_se3 *actual,double out[6]);
vmar_geo_status vmar_geo_se3_log_differential(const double xi[6],int right,double out[36]);
/* Additive F transport. SE3 input layout: R[9], p[3], to, from. */
uint32_t vmar_geo_f_abi(void);
vmar_geo_status vmar_geo_f_sizes(int32_t op,size_t counts[3]);
vmar_geo_status vmar_geo_f_eval(int32_t op,const double *a,size_t ac,const double *b,size_t bc,double *out,size_t oc);
void vmar_geo_f_bridge(int *op,double *a,int *ac,double *b,int *bc,double *out,int *oc,int *status);
#ifdef __cplusplus
}
#endif
#include "geometry.h"
#include "integration.h"
#endif

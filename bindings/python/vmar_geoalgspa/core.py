"""C23 FFI wrapper. Inputs are row-major; outputs use the same convention."""
import ctypes as ct
import ctypes.util
import os

class GeometryError(RuntimeError):
    """Native status is available as ``status``; no numerical fallback."""
    def __init__(self, status):
        self.status = status
        message = {1:"invalid argument",2:"nonfinite input/result",3:"incompatible frame",
                   4:"invalid geometry",5:"NumAlg failure",6:"binary64 range exceeded",
                   7:"unsupported floating-point environment",8:"invalid buffer capacity"}.get(status,"unknown")
        super().__init__(f"vMAR.GeoAlgSpa native status {status}: {message}")

FUNDAMENTALS = {name: i for i, name in enumerate((
    "unit2", "unit3", "wedge2", "angle2", "cross3", "angle3", "project2", "project3",
    "skew3", "unskew3", "outer2", "outer3", "reframe2", "reframe3", "so2_from_angle",
    "so2_to_angle", "so2_compose", "so2_inverse", "so2_apply", "so2_to_matrix", "so2_from_matrix",
    "hamilton", "quat_conjugate", "quat_inverse", "quat_from_axis_angle", "quat_to_axis_angle", "quat_apply",
    "so3_compose", "so3_inverse", "so3_apply", "so3_diagnostics", "quat_normalize", "quat_compose",
    "quat_to_so3", "so3_to_quat", "so2_check", "so3_check"), 1)}

LIE = {'so2_hat': 1, 'so2_vee': 2, 'so3_hat': 3, 'so3_vee': 4, 'se2_hat': 5, 'se2_vee': 6, 'se3_hat': 7, 'se3_vee': 8, 'so2_exp': 9, 'so2_log': 10, 'so3_exp': 11, 'so3_log': 12, 'se2_exp': 13, 'se2_log': 14, 'se2_identity': 15, 'se2_compose': 16, 'se2_inverse': 17, 'se2_apply': 18, 'se2_adjoint': 19, 'se3_exp': 20, 'se3_log': 21, 'se3_identity': 22, 'se3_compose': 23, 'se3_inverse': 24, 'se3_apply': 25, 'se3_adjoint': 26, 'so2_adjoint': 27, 'so3_adjoint': 28, 'so2_ad': 29, 'so3_ad': 30, 'se2_ad': 31, 'se3_ad': 32, 'so2_jl': 33, 'so2_jr': 34, 'so3_jl': 35, 'so3_jr': 36, 'se2_jl': 37, 'se2_jr': 38, 'se3_jl': 39, 'se3_jr': 40}

class GeoAlgSpa:
    def __init__(self, library=None):
        path = library or os.environ.get("VMAR_GEOALGSPA_LIB") or ct.util.find_library("vmar_geoalgspa")
        if not path:
            raise OSError("Install vMAR.GeoAlgSpa and set VMAR_GEOALGSPA_LIB to its shared library")
        self._lib = ct.CDLL(path)
        self._bridge = self._lib.vmar_geo_bridge
        p_int = ct.POINTER(ct.c_int)
        p_double = ct.POINTER(ct.c_double)
        self._bridge.argtypes = [p_int, p_double, p_double, p_double, p_int, p_int]
        self._bridge.restype = None
        try:
            self._abi_a = self._lib.vmar_geo_a_abi
            self._a_sizes = self._lib.vmar_geo_a_sizes
            self._a_eval = self._lib.vmar_geo_a_eval
        except AttributeError as exc:
            raise OSError("MP-F3-A requires the 0.2.0 candidate native library") from exc
        self._abi_a.argtypes = []
        self._abi_a.restype = ct.c_uint32
        if self._abi_a() != 10000:
            raise OSError("Incompatible MP-F3-A FFI protocol")
        self._a_sizes.argtypes = [ct.c_int32, ct.POINTER(ct.c_size_t)]
        self._a_sizes.restype = ct.c_int
        self._a_eval.argtypes = [ct.c_int32,p_double,ct.c_size_t,p_double,ct.c_size_t,p_double,ct.c_size_t]
        self._a_eval.restype = ct.c_int

    def fundamental_sizes(self, operation):
        """Return (a length, b length, output length) from the native contract."""
        if operation not in FUNDAMENTALS:
            raise ValueError(f"Unknown MP-F3-A operation: {operation}")
        sizes = (ct.c_size_t * 3)()
        status = self._a_sizes(FUNDAMENTALS[operation], sizes)
        if status:
            raise GeometryError(status)
        return tuple(sizes)

    def fundamental(self, operation, a, b=()):
        """Execute one C23 operation by name; flat row-major inputs and output tuple.

        See docs/API.md for names, dimensions, units and representations.
        The operation's shape is queried directly from the native library.
        """
        ac, bc, oc = self.fundamental_sizes(operation)
        a, b = tuple(a), tuple(b)
        if len(a) != ac or len(b) != bc:
            raise ValueError(f"{operation} expects lengths ({ac}, {bc}); received ({len(a)}, {len(b)})")
        aa = (ct.c_double * ac)(*a)
        bb = (ct.c_double * bc)(*b) if bc else None
        zz = (ct.c_double * oc)()
        status = self._a_eval(FUNDAMENTALS[operation], aa, ac, bb, bc, zz, oc)
        if status:
            raise GeometryError(status)
        return tuple(zz)

    def _bind_lie(self):
        if hasattr(self, "_b_eval"):
            return
        abi = self._lib.vmar_geo_b_abi
        abi.argtypes = []
        abi.restype = ct.c_uint32
        if abi() != 10000:
            raise OSError("Incompatible MP-F3-B FFI protocol")
        self._b_sizes = self._lib.vmar_geo_b_sizes
        self._b_sizes.argtypes = [ct.c_int32, ct.POINTER(ct.c_size_t)]
        self._b_sizes.restype = ct.c_int
        self._b_eval = self._lib.vmar_geo_b_eval
        pd = ct.POINTER(ct.c_double)
        self._b_eval.argtypes = [ct.c_int32,pd,ct.c_size_t,pd,ct.c_size_t,pd,ct.c_size_t]
        self._b_eval.restype = ct.c_int

    def lie_sizes(self, operation):
        """Return native (a, b, output) sizes; see docs/API_MP_F3_B.md."""
        self._bind_lie()
        if operation not in LIE:
            raise ValueError(f"Unknown MP-F3-B operation: {operation}")
        sizes = (ct.c_size_t * 3)()
        status = self._b_sizes(LIE[operation], sizes)
        if status:
            raise GeometryError(status)
        return tuple(sizes)

    def lie(self, operation, a, b=()):
        """Execute one native B operation; row-major matrices; angular-first twists.

        SE2 poses: c,s,px,py,to,from. SE3: R(9),p(3),to,from.
        """
        ac, bc, oc = self.lie_sizes(operation)
        a, b = tuple(a), tuple(b)
        if len(a) != ac or len(b) != bc:
            raise ValueError(f"{operation} expects lengths ({ac}, {bc})")
        aa = (ct.c_double * ac)(*a)
        bb = (ct.c_double * bc)(*b) if bc else None
        zz = (ct.c_double * oc)()
        status = self._b_eval(LIE[operation], aa, ac, bb, bc, zz, oc)
        if status:
            raise GeometryError(status)
        return tuple(zz)

    def lie_jacobian_h(self, group, x, right=False, iteration_budget=4096):
        """Evaluate a Lie Jacobian through NumAlg 1.3.0 NA-H.

        Returns a flat row-major tuple. ``group`` is ``so2``, ``so3``,
        ``se2`` or ``se3``; angular coordinates are in radians. This additive
        path uses caller-owned buffers and leaves the legacy B API unchanged.
        """
        groups = {"so2": (1, 1), "so3": (2, 3), "se2": (3, 3), "se3": (4, 6)}
        if group not in groups:
            raise ValueError("group must be one of so2, so3, se2, se3")
        if not isinstance(right, bool):
            raise ValueError("right must be bool")
        if (not isinstance(iteration_budget, int) or iteration_budget <= 0
                or iteration_budget > 2147483647):
            raise ValueError("iteration_budget must be an integer in 1..2147483647")
        code, n = groups[group]
        x = tuple(x)
        if len(x) != n:
            raise ValueError(f"{group} expects {n} algebra coordinates")
        try:
            abi = self._lib.vmar_geo_h_abi
            query = self._lib.vmar_geo_lie_jacobian_h_workspace_bridge
            run = self._lib.vmar_geo_lie_jacobian_h_bridge
        except AttributeError as exc:
            raise OSError("This operation requires vMAR.GeoAlgSpa 1.2.0 and NumAlg 1.3.0") from exc
        p_int = ct.POINTER(ct.c_int)
        p_double = ct.POINTER(ct.c_double)
        abi.argtypes = []
        abi.restype = ct.c_uint32
        if abi() != 10000:
            raise OSError("Incompatible GeoAlgSpa H FFI protocol")
        query.argtypes = [p_int, p_int, p_int, p_int]
        query.restype = None
        run.argtypes = [p_int, p_double, p_int, p_int, p_double, p_int,
                        p_double, p_int, p_int, p_int]
        run.restype = None
        cgroup, out_n, work_n, status = ct.c_int(code), ct.c_int(), ct.c_int(), ct.c_int(-1)
        query(ct.byref(cgroup), ct.byref(out_n), ct.byref(work_n), ct.byref(status))
        if status.value:
            raise GeometryError(status.value)
        aa = (ct.c_double * n)(*x)
        out = (ct.c_double * out_n.value)()
        workspace = (ct.c_double * work_n.value)()
        xc, right_c, oc = ct.c_int(n), ct.c_int(int(right)), ct.c_int(out_n.value)
        wc, budget, status = ct.c_int(work_n.value), ct.c_int(iteration_budget), ct.c_int(-1)
        run(ct.byref(cgroup), aa, ct.byref(xc), ct.byref(right_c), out,
            ct.byref(oc), workspace, ct.byref(wc), ct.byref(budget), ct.byref(status))
        if status.value:
            raise GeometryError(status.value)
        return tuple(out)

    def cross3(self, a, b):
        """Right-handed vector product."""
        return self.fundamental("cross3", a, b)

    def so2_from_angle(self, angle):
        """Return the unit-complex representation (cos, sin), angle in radians."""
        return self.fundamental("so2_from_angle", (angle,))

    def so2_compose(self, a, b):
        """Compose two SO(2) unit-complex rotations."""
        return self.fundamental("so2_compose", a, b)

    def hamilton(self, a, b):
        """Raw Hamilton product: no normalization or sign canonicalization."""
        return self.fundamental("hamilton", a, b)

    def quaternion_from_axis_angle(self, axis, angle):
        """Return a unit orientation quaternion in wxyz order."""
        return self.fundamental("quat_from_axis_angle", axis, (angle,))

    def rotation_diagnostics(self, r):
        """Return (max Gram residual, determinant, abs(det-1))."""
        return self.fundamental("so3_diagnostics", r)

    def _call(self, operation, a, b=(), frames=(1, 1, 1, 1), output_length=12):
        a, b, frames = list(a), list(b), list(frames)
        expected={1:(4,0),2:(4,4),3:(3,0),4:(9,0),5:(12,12),
                  6:(12,0),7:(12,3),8:(6,0),9:(12,0),
                  10:(12,0),11:(4,0),12:(9,0)}
        if operation not in expected or (len(a),len(b))!=expected[operation]:
            raise ValueError(f"Operation {operation} expects input lengths {expected.get(operation)}")
        if len(frames)!=4:
            raise ValueError("Expected exactly four frame ids")
        if any(not isinstance(x, int) or x<=0 or x>=2**31 for x in frames):
            raise ValueError("Frame ids must be positive signed 32-bit integers")
        if output_length not in (3,4,6,9,12,36):
            raise ValueError("Invalid output length")
        aa=(ct.c_double*12)(*(a+[0.0]*(12-len(a))))
        bb=(ct.c_double*12)(*(b+[0.0]*(12-len(b))))
        out=(ct.c_double*36)()
        f=(ct.c_int*4)(*frames)
        op=ct.c_int(operation)
        status=ct.c_int(-1)
        self._bridge(ct.byref(op),aa,bb,out,f,ct.byref(status))
        if status.value:
            raise GeometryError(status.value)
        return tuple(out[:output_length]), tuple(f)

    def normalize_quaternion(self, q):
        return self._call(1,q,output_length=4)[0]
    def multiply_quaternions(self, a,b):
        return self._call(2,a,b,output_length=4)[0]
    def exp_so3(self, omega):
        return self._call(3,omega,output_length=9)[0]
    def log_so3(self, rotation):
        return self._call(4,rotation,output_length=3)[0]
    def quaternion_to_so3(self, q):
        return self._call(11,q,output_length=9)[0]
    def so3_to_quaternion(self, rotation):
        return self._call(12,rotation,output_length=4)[0]
    def exp_se3(self, twist, to_frame, from_frame):
        return self._call(8,twist,frames=(to_frame,from_frame,1,1),output_length=12)[0]
    def log_se3(self, pose, to_frame, from_frame):
        return self._call(9,pose,frames=(to_frame,from_frame,1,1),output_length=6)[0]
    def inverse(self,pose,to_frame,from_frame):
        return self._call(6,pose,frames=(to_frame,from_frame,1,1),output_length=12)[:]
    def compose(self,a,a_to,a_from,b,b_to,b_from):
        return self._call(5,a,b,frames=(a_to,a_from,b_to,b_from),output_length=12)[:]
    def apply(self,pose,point,to_frame,from_frame):
        return self._call(7,pose,point,frames=(to_frame,from_frame,1,1),output_length=3)[0]
    def adjoint(self,pose,to_frame,from_frame):
        return self._call(10,pose,frames=(to_frame,from_frame,1,1),output_length=36)[0]

    def spatial(self, operation, a, b=()):
        """Consume C23 spatial operations; row-major; angular-first."""
        if operation not in SPATIAL:
            raise ValueError(f"Unknown spatial operation: {operation}")
        abi = self._lib.vmar_geo_c_abi
        abi.argtypes=[]; abi.restype=ct.c_int32
        if abi()!=10000: raise OSError("Incompatible C protocol")
        sizes=self._lib.vmar_geo_c_sizes
        sizes.argtypes=[ct.c_int32,ct.POINTER(ct.c_size_t)];sizes.restype=ct.c_int
        d=(ct.c_size_t*3)();op=SPATIAL[operation]; status=sizes(op,d)
        if status: raise GeometryError(status)
        ac,bc,oc=d;a,b=tuple(a),tuple(b)
        if len(a)!=ac or len(b)!=bc: raise ValueError("Invalid spatial dimensions")
        pd=ct.POINTER(ct.c_double); run=self._lib.vmar_geo_c_eval
        run.argtypes=[ct.c_int32,pd,ct.c_size_t,pd,ct.c_size_t,pd,ct.c_size_t];run.restype=ct.c_int
        aa=(ct.c_double*ac)(*a);bb=(ct.c_double*bc)(*b) if bc else None;out=(ct.c_double*oc)()
        status=run(op,aa,ac,bb,bc,out,oc)
        if status: raise GeometryError(status)
        return tuple(out)

    def geometry_sizes(self, operation):
        """Return native sizes for a MP-F3-D operation."""
        if operation not in GEOMETRY:
            raise ValueError(f"Unknown D operation: {operation}")
        abi = self._lib.vmar_geo_d_abi
        abi.argtypes=[]; abi.restype=ct.c_uint32
        if abi()!=10000: raise OSError("Incompatible D protocol")
        sizes=self._lib.vmar_geo_d_sizes
        sizes.argtypes=[ct.c_int32,ct.POINTER(ct.c_size_t)];sizes.restype=ct.c_int
        d=(ct.c_size_t*3)();status=sizes(GEOMETRY[operation],d)
        if status: raise GeometryError(status)
        return tuple(d)

    def geometry(self, operation, a, b=()):
        """Native D operation, packed row-major arrays; see API_MP_F3_D.md."""
        ac,bc,oc=self.geometry_sizes(operation); a,b=tuple(a),tuple(b)
        if len(a)!=ac or len(b)!=bc: raise ValueError("Invalid D dimensions")
        pd=ct.POINTER(ct.c_double);run=self._lib.vmar_geo_d_eval
        run.argtypes=[ct.c_int32,pd,ct.c_size_t,pd,ct.c_size_t,pd,ct.c_size_t];run.restype=ct.c_int
        aa=(ct.c_double*ac)(*a);bb=(ct.c_double*bc)(*b) if bc else None;out=(ct.c_double*oc)()
        status=run(GEOMETRY[operation],aa,ac,bb,bc,out,oc)
        if status: raise GeometryError(status)
        return tuple(out)

    def integration_sizes(self, operation):
        """Return native sizes for a MP-F3-E operation."""
        if operation not in INTEGRATION:
            raise ValueError(f"Unknown E operation: {operation}")
        abi = self._lib.vmar_geo_e_abi
        abi.argtypes=[]; abi.restype=ct.c_uint32
        if abi()!=10000: raise OSError("Incompatible E protocol")
        sizes=self._lib.vmar_geo_e_sizes
        sizes.argtypes=[ct.c_int32,ct.POINTER(ct.c_size_t)];sizes.restype=ct.c_int
        d=(ct.c_size_t*3)();status=sizes(INTEGRATION[operation],d)
        if status: raise GeometryError(status)
        return tuple(d)

    def integration(self, operation, a, b=()):
        """Native E operation, packed row-major arrays; see API_MP_F3_E.md."""
        ac,bc,oc=self.integration_sizes(operation); a,b=tuple(a),tuple(b)
        if len(a)!=ac or len(b)!=bc: raise ValueError("Invalid E dimensions")
        pd=ct.POINTER(ct.c_double);run=self._lib.vmar_geo_e_eval
        run.argtypes=[ct.c_int32,pd,ct.c_size_t,pd,ct.c_size_t,pd,ct.c_size_t];run.restype=ct.c_int
        aa=(ct.c_double*ac)(*a);bb=(ct.c_double*bc)(*b) if bc else None;out=(ct.c_double*oc)()
        status=run(INTEGRATION[operation],aa,ac,bb,bc,out,oc)
        if status: raise GeometryError(status)
        return tuple(out)

    def _bind_task(self):
        if hasattr(self, "_f_eval"):
            return
        abi = self._lib.vmar_geo_f_abi
        abi.argtypes = []; abi.restype = ct.c_uint32
        if abi() != 10000: raise OSError("Incompatible GEO-H02 F protocol")
        self._f_sizes = self._lib.vmar_geo_f_sizes
        self._f_sizes.argtypes = [ct.c_int32, ct.POINTER(ct.c_size_t)]; self._f_sizes.restype = ct.c_int
        self._f_eval = self._lib.vmar_geo_f_eval
        pd = ct.POINTER(ct.c_double)
        self._f_eval.argtypes = [ct.c_int32,pd,ct.c_size_t,pd,ct.c_size_t,pd,ct.c_size_t]
        self._f_eval.restype = ct.c_int

    def task_sizes(self, operation):
        self._bind_task()
        if operation not in TASK: raise ValueError(f"Unknown GEO-H02 operation: {operation}")
        d=(ct.c_size_t*3)(); status=self._f_sizes(TASK[operation],d)
        if status: raise GeometryError(status)
        return tuple(d)

    def task(self, operation, a, b):
        ac,bc,oc=self.task_sizes(operation); a,b=tuple(a),tuple(b)
        if len(a)!=ac or len(b)!=bc: raise ValueError("Invalid GEO-H02 dimensions")
        aa=(ct.c_double*ac)(*a); bb=(ct.c_double*bc)(*b); out=(ct.c_double*oc)()
        status=self._f_eval(TASK[operation],aa,ac,bb,bc,out,oc)
        if status: raise GeometryError(status)
        return tuple(out)

    def se3_pose_error(self, reference, actual):
        """Return log(reference^-1 actual); each pose is [R(9),p(3),to,from]."""
        return self.task("se3_pose_error", reference, actual)

    def se3_log_differential(self, xi, right=False):
        """Return J_l(xi)^-1 or J_r(xi)^-1 for left/right perturbations."""
        return self.task("se3_log_differential", xi, (1.0 if right else 0.0,))

TASK={"se3_pose_error":1,"se3_log_differential":2}

SPATIAL={name:i+1 for i,name in enumerate(("motion","force","cross_motion","cross_force","inertia","inertia_check","inertia_reframe","momentum","energy","power"))}

GEOMETRY={'project_line2': 1, 'project_line3': 2, 'project_segment2': 3, 'project_segment3': 4, 'project_plane2': 5, 'project_plane3': 6, 'lines2': 7, 'lines3': 8, 'segments2': 9, 'line_plane3': 10, 'planes3': 11, 'interp_so2': 12, 'interp_so3': 13, 'interp_se2': 14, 'interp_se3': 15, 'jac_line2': 16, 'jac_line3': 17, 'jac_segment2': 18, 'jac_segment3': 19, 'jac_plane2': 20, 'jac_plane3': 21, 'point_jacobian': 22, 'point_tangents3': 23, 'point_tangents6': 24, 'segment_pair2': 25, 'segment_pair3': 26, 'line_condition2': 27, 'line_condition3': 28, 'interp_quat': 29}

INTEGRATION={name:i+1 for i,name in enumerate(("chain_compose","chain_apply","chain_jacobian","chain_tangents3","chain_tangents6","chain_spatial","chain_proximity"))}

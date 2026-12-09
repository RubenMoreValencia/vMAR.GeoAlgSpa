"""Independent oracle (SciPy is NEVER used by the vMAR.GeoAlgSpa engine).

Run with VMAR_GEOALGSPA_LIB pointing to compiled GeoAlgSpa and PYTHONPATH to bindings/python.
"""
import json
import math
import platform
import random
import sys
import numpy as np
import scipy
from scipy.linalg import expm
from scipy.spatial.transform import Rotation
from vmar_geoalgspa import GeoAlgSpa

rng=random.Random(74103)
g=GeoAlgSpa()
cases=0
max_so3=max_se3=max_log=max_adj=0.0

def skew(w):
    x,y,z=w
    return np.array([[0,-z,y],[z,0,-x],[-y,x,0]],dtype=float)

def check(x, y, limit=1e-10):
    value=float(np.max(np.abs(np.asarray(x)-np.asarray(y))))
    if value>limit:
        raise AssertionError(f"error={value:.17g} limit={limit} source={x} ref={y}")
    return value

special_angles=[0,1e-12,1e-8,1e-5,1e-3,.1,math.pi-1e-6,math.pi-1e-9]
for case in range(308):
    w=np.array([rng.uniform(-1,1) for _ in range(3)],dtype=float)
    w=w/max(np.linalg.norm(w),1e-12)
    angle=special_angles[case] if case<len(special_angles) else rng.random()*(math.pi-1e-4)
    w=w*angle
    R=np.array(g.exp_so3(w),dtype=float).reshape(3,3)
    R_ref=Rotation.from_rotvec(w).as_matrix()
    max_so3=max(max_so3,check(R,R_ref,2e-9))
    xi=np.array(list(w)+[rng.uniform(-2,2) for _ in range(3)],dtype=float)
    native=np.array(g.exp_se3(xi,1,2))
    hat=np.zeros((4,4),dtype=float)
    hat[:3,:3]=skew(w)
    hat[:3,3]=xi[3:]
    ref=expm(hat)
    T=np.eye(4);T[:3,:3]=native[:9].reshape(3,3);T[:3,3]=native[9:]
    max_se3=max(max_se3,check(T,ref,2e-9))
    xi_again=np.array(g.log_se3(native,1,2))
    # At the pi branch, axis sign selection is arbitrary: compare exp(log) in SE3.
    T_again=np.array(g.exp_se3(xi_again,1,2))
    max_log=max(max_log,check(T_again,native,2e-9))
    adj=np.array(g.adjoint(native,1,2)).reshape(6,6)
    adj_ref=np.zeros((6,6));adj_ref[:3,:3]=T[:3,:3]
    adj_ref[3:,:3]=skew(T[:3,3])@T[:3,:3]
    adj_ref[3:,3:]=T[:3,:3]
    max_adj=max(max_adj,check(adj,adj_ref,2e-9))
    cases+=1

result={"status":"PASS","cases":cases,"max_abs_error_so3":max_so3,
        "max_abs_error_se3":max_se3,"max_abs_error_exp_log":max_log,
        "max_abs_error_adjoint":max_adj,
        "python":platform.python_version(),"scipy":scipy.__version__,
        "numpy":np.__version__,"platform":platform.platform(),
        "note":"Independent SciPy oracles; engine calls only C23 and NumAlg"}
print(json.dumps(result,indent=2,ensure_ascii=False))

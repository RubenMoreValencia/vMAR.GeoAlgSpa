"""GEO-E01--E03 independent oracles. NumPy, SciPy, cmath and Fraction are
validation only, never dependencies of the C23 engine or Python wrapper.
Protocol: seed 74103, 256 nominal scenarios, 128 exponent-spread scenarios,
fixed adversarial fixtures; tolerances declared before generating the bank.
"""
import cmath
import collections
from fractions import Fraction
import json
import math
import platform
import random
import struct
import sys
import numpy as np
import scipy
from scipy.spatial.transform import Rotation
from vmar_geoalgspa import GeoAlgSpa, GeometryError, FUNDAMENTALS

SEED=74103
NOMINAL=256
EXTREME=128
ATOL=3e-12
RTOL=3e-12
rng=np.random.default_rng(SEED)
py_rng=random.Random(SEED)
g=GeoAlgSpa()
counts=collections.Counter()
max_error=collections.defaultdict(float)
max_scaled_error=collections.defaultdict(float)
exact=collections.Counter()
rejections=collections.Counter()
exact_components=collections.Counter()

def native(name,a,b=()):
    return np.asarray(g.fundamental(name,np.asarray(a).ravel(),np.asarray(b).ravel()),dtype=float)

def check(name,actual,ref,group=None,atol=ATOL,rtol=RTOL):
    key=group or name
    a=np.asarray(actual,dtype=float).ravel(); b=np.asarray(ref,dtype=float).ravel()
    if a.shape!=b.shape or not np.all(np.isfinite(a)) or not np.all(np.isfinite(b)):
        raise AssertionError((name,a,b,'shape or finitude'))
    d=np.abs(a-b); limits=atol+rtol*np.abs(b)
    if not np.all(d<=limits):raise AssertionError((name,a,b,d,limits))
    counts[key]+=1
    max_error[key]=max(max_error[key],float(np.max(d)))
    max_scaled_error[key]=max(max_scaled_error[key],float(np.max(d/limits)))

def phase(theta):
    p=math.atan2(math.sin(theta),math.cos(theta))
    return math.pi if p<=-math.pi else p

def canon(q):
    q=np.asarray(q,dtype=float);q=q/np.linalg.norm(q)
    for e in q:
        if e!=0:
            return -q if e<0 else q
    raise AssertionError('zero quaternion in oracle')

def qrot(q):return Rotation.from_quat([q[1],q[2],q[3],q[0]])
def rquat(r):
    x,y,z,w=r.as_quat()
    return canon([w,x,y,z])

def f(x):return Fraction.from_float(float(x))
def cross_ref(a,b):
    return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]
def hamilton_ref(a,b):
    u,v=a[1:],b[1:];w=cross_ref(u,v)
    return [a[0]*b[0]-sum(x*y for x,y in zip(u,v))]+[a[0]*v[i]+b[0]*u[i]+w[i] for i in range(3)]

def exact_check(name,a,b,ref):
    try:
        expected=[float(x) for x in ref]
        overflow=not all(math.isfinite(x) for x in expected)
    except OverflowError:
        expected=[];overflow=True
    try: actual=g.fundamental(name,a,b)
    except GeometryError as e:
        if not overflow or e.status!=6:raise AssertionError((name,a,b,e.status,overflow)) from e
        rejections[name]+=1;return
    if overflow:raise AssertionError((name,'range error required',actual))
    for i,(x,y) in enumerate(zip(actual,expected)):
        if struct.pack('>d',x)!=struct.pack('>d',y):raise AssertionError((name,i,a,b,x,y,'different bits'))
    if len(actual)!=len(expected):raise AssertionError(name)
    exact[name]+=1;exact_components[name]+=len(expected)

for _ in range(NOMINAL):
    a2,b2=rng.normal(size=(2,2));a3,b3=rng.normal(size=(2,3))
    for n,a,b in [(2,a2,b2),(3,a3,b3)]:
        ua=a/np.linalg.norm(a);ub=b/np.linalg.norm(b)
        check(f'unit{n}',native(f'unit{n}',a),ua)
        check(f'project{n}',native(f'project{n}',a,b),ub*np.dot(a,ub))
        check(f'outer{n}',native(f'outer{n}',a,b),np.outer(a,b))
    a=[f(x) for x in a2];b=[f(x) for x in b2]
    exact_check('wedge2',a2,b2,[a[0]*b[1]-a[1]*b[0]])
    a=[f(x) for x in a3];b=[f(x) for x in b3]
    exact_check('cross3',a3,b3,cross_ref(a,b))
    check('angle2',native('angle2',a2,b2),[cmath.phase(complex(*b2)/complex(*a2))])
    check('angle3',native('angle3',a3,b3),[math.atan2(np.linalg.norm(np.cross(a3,b3)),np.dot(a3,b3))])
    x,y,z=a3;skew=np.array([[0,-z,y],[z,0,-x],[-y,x,0]])
    check('skew3',native('skew3',a3),skew);check('unskew3',native('unskew3',skew),a3)
    theta,phi=rng.uniform(-4*math.pi,4*math.pi,2)
    z1,z2=cmath.rect(1,theta),cmath.rect(1,phi)
    r1=native('so2_from_angle',[theta]);r2=native('so2_from_angle',[phi])
    check('so2_from_angle',r1,[z1.real,z1.imag]);check('so2_from_angle',r2,[z2.real,z2.imag])
    check('so2_to_angle',native('so2_to_angle',r1),[phase(theta)])
    w=z1*z2;check('so2_compose',native('so2_compose',r1,r2),[w.real,w.imag])
    check('so2_inverse',native('so2_inverse',r1),[z1.real,-z1.imag])
    w=z1*complex(*a2);check('so2_apply',native('so2_apply',r1,a2),[w.real,w.imag])
    R2=np.array([[z1.real,-z1.imag],[z1.imag,z1.real]])
    check('so2_to_matrix',native('so2_to_matrix',r1),R2)
    check('so2_from_matrix',native('so2_from_matrix',R2),[z1.real,z1.imag])
    check('so2_check',native('so2_check',r1,[1e-10]),[1])
    T2=rng.normal(size=(2,2));check('reframe2',native('reframe2',T2,r1),R2@T2@R2.T)
    q,p=rng.normal(size=(2,4));fq=[f(x) for x in q];fp=[f(x) for x in p]
    exact_check('hamilton',q,p,hamilton_ref(fq,fp))
    check('quat_conjugate',native('quat_conjugate',q),q*[1,-1,-1,-1])
    check('quat_inverse',native('quat_inverse',q),q*[1,-1,-1,-1]/np.dot(q,q))
    check('quat_normalize',native('quat_normalize',q),canon(q))
    qr,pr=qrot(q),qrot(p);R=qr.as_matrix();S=pr.as_matrix()
    check('quat_compose',qrot(native('quat_compose',q,p)).as_matrix(),(qr*pr).as_matrix())
    check('quat_to_so3',native('quat_to_so3',q),R)
    check('quat_to_so3_sign',native('quat_to_so3',-q),R)
    check('so3_to_quat',qrot(native('so3_to_quat',R)).as_matrix(),R)
    check('quat_apply',native('quat_apply',q,a3),qr.apply(a3))
    angle=rng.uniform(-2*math.pi,2*math.pi);axis=b3/np.linalg.norm(b3)
    qa=native('quat_from_axis_angle',b3,[angle])
    check('quat_from_axis_angle',qrot(qa).as_matrix(),Rotation.from_rotvec(axis*angle).as_matrix())
    aa=native('quat_to_axis_angle',qa)
    if not (0<=aa[3]<=math.pi+1e-15):raise AssertionError(('principal axis angle',aa))
    check('quat_to_axis_angle',Rotation.from_rotvec(aa[:3]*aa[3]).as_matrix(),qrot(qa).as_matrix())
    check('so3_compose',native('so3_compose',R,S),R@S)
    check('so3_inverse',native('so3_inverse',R),R.T)
    check('so3_apply',native('so3_apply',R,a3),R@a3)
    D=np.max(np.abs(R.T@R-np.eye(3)));det=np.linalg.det(R)
    check('so3_diagnostics',native('so3_diagnostics',R),[D,det,abs(det-1)])
    check('so3_check',native('so3_check',R,[1e-10]),[1])
    T3=rng.normal(size=(3,3));check('reframe3',native('reframe3',T3,R),R@T3@R.T)

# Exponent spread: independent rational arithmetic, including exact rounding,
# cancellation, subnormal results and required explicit out-of-range failures.
exponents=[-1073,-1022,-900,-510,-200,-10,0,10,200,510,900,1023]
def random_binary64():
    return math.ldexp(py_rng.uniform(.5,1)*py_rng.choice((-1,1)),py_rng.choice(exponents))
for _ in range(EXTREME):
    x=[random_binary64() for _ in range(4)];y=[random_binary64() for _ in range(4)]
    a,b=[f(t) for t in x],[f(t) for t in y]
    exact_check('wedge2',x[:2],y[:2],[a[0]*b[1]-a[1]*b[0]])
    exact_check('cross3',x[:3],y[:3],cross_ref(a[:3],b[:3]))
    exact_check('hamilton',x,y,hamilton_ref(a,b))
mx=sys.float_info.max;small=math.ulp(0.)
for v in [mx,small]:
    check('unit2_extreme',native('unit2',[v,v]),[math.sqrt(.5)]*2,atol=2e-15,rtol=2e-15)
    check('unit3_extreme',native('unit3',[v,v,v]),[1/math.sqrt(3)]*3,atol=2e-15,rtol=2e-15)
    check('quat_normalize_extreme',native('quat_normalize',[v]*4),[.5]*4,atol=2e-15,rtol=2e-15)
for v in [mx,math.ldexp(1.,512),math.ldexp(1.,-537),small]:
    exact_check('cross3',[v,v,0],[v,v,0],[Fraction(0)]*3)
    exact_check('wedge2',[v,v],[v,v],[Fraction(0)])
# Direct unit and projection tests at extreme scale using relative scaling.
check('project2_extreme',native('project2',[mx,mx],[1,1])/mx,[1,1],atol=3e-15,rtol=3e-15)
check('quat_inverse_extreme',native('quat_inverse',[mx,mx,mx,mx])*mx,[.25,-.25,-.25,-.25],atol=3e-15,rtol=3e-15)
for angle in [0.,1e-12,-1e-12,math.pi-1e-10,math.pi,-math.pi,math.pi+1e-10,2*math.pi,1e6]:
    r=native('so2_from_angle',[angle]);ref=cmath.rect(1,angle)
    check('so2_angle_frontier',r,[ref.real,ref.imag])
    check('so2_angle_frontier',native('so2_to_matrix',r),[[ref.real,-ref.imag],[ref.imag,ref.real]])
    q=native('quat_from_axis_angle',[1,2,3],[angle]);ref3=Rotation.from_rotvec(np.array([1,2,3])/math.sqrt(14)*angle).as_matrix()
    # For large 1e6 angles, reference uses a rounded vector norm; compare
    # independent rotation with separately constructed unit axis instead.
    if angle==1e6:
        ref3=qrot([math.cos(angle/2),*(math.sin(angle/2)*np.array([1,2,3])/math.sqrt(14))]).as_matrix()
    check('quat_angle_frontier',qrot(q).as_matrix(),ref3)
    aa=native('quat_to_axis_angle',q)
    check('quat_angle_frontier',Rotation.from_rotvec(aa[:3]*aa[3]).as_matrix(),qrot(q).as_matrix())

report={
 'status':'PASS','seed':SEED,'nominal_scenarios':NOMINAL,'exponent_spread_scenarios':EXTREME,
 'nominal_and_frontier_comparisons':sum(counts.values()),'exact_successes':sum(exact.values()),
 'exact_components_bitwise':sum(exact_components.values()),'expected_range_rejections':sum(rejections.values()),
 'total_native_oracle_comparisons':sum(counts.values())+sum(exact.values())+sum(rejections.values()),
 'nominal_tolerance':{'atol':ATOL,'rtol':RTOL},
 'max_absolute_error_by_operation':dict(sorted(max_error.items())),
 'max_scaled_error_by_operation':dict(sorted(max_scaled_error.items())),
 'comparisons_by_operation':dict(sorted(counts.items())),
 'bitwise_calls_by_operation':dict(sorted(exact.items())),
 'bitwise_components_by_operation':dict(sorted(exact_components.items())),
 'range_rejections_by_operation':dict(sorted(rejections.items())),
 'python':platform.python_version(),'numpy':np.__version__,'scipy':scipy.__version__,
 'platform':platform.platform(),
 'note':'No exactness claim for trig, normalization, tensor compositions or inverse. Fraction used only for three exact-reduction families.'}
print(json.dumps(report,indent=2,ensure_ascii=False))

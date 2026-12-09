"""Independent spatial algebra reference, seed fixed, no production math in Python."""
import json, numpy as np
from scipy.spatial.transform import Rotation
from vmar_geoalgspa import GeoAlgSpa, GeometryError
rng=np.random.default_rng(4309); g=GeoAlgSpa(); counts={}; errors={}
def check(name,actual,expected):
    a=np.asarray(actual); b=np.asarray(expected); delta=float(np.max(np.abs(a-b)))
    if not np.allclose(a,b,rtol=1e-11,atol=1e-11): raise AssertionError((name,delta,a,b))
    counts[name]=counts.get(name,0)+1;errors[name]=max(errors.get(name,0),delta)
def skew(p):
    x,y,z=p;return np.array([[0,-z,y],[z,0,-x],[-y,x,0]])
for k in range(128):
    R=Rotation.from_rotvec(rng.normal(size=3)).as_matrix(); p=rng.normal(size=3);t=np.r_[R.ravel(),p,1,2]
    v,w,f=rng.normal(size=(3,6)); m=rng.uniform(.1,5); c=rng.normal(size=3);Q=rng.normal(size=(3,3));S=Q@Q.T;ic=np.trace(S)*np.eye(3)-S
    X=np.block([[R,np.zeros((3,3))],[skew(p)@R,R]]);D=np.linalg.inv(X).T
    K=np.block([[skew(v[:3]),np.zeros((3,3))],[skew(v[3:]),skew(v[:3])]])
    C=skew(c);I=np.block([[ic+m*C@C.T,m*C],[m*C.T,m*np.eye(3)]])
    V=g.spatial('motion',t,v); F=g.spatial('force',t,f); I0=g.spatial('inertia',np.r_[m,c,ic.ravel()]); IA=g.spatial('inertia_reframe',t,I0)
    check('motion',V,X@v);check('force',F,D@f);check('power',g.spatial('power',V,F),v@f)
    check('cross_motion',g.spatial('cross_motion',v,w),K@w);check('cross_force',g.spatial('cross_force',v,f),-K.T@f)
    check('inertia',I0,I.ravel());check('inertia_reframe',IA,(D@I@D.T).ravel());check('inertia_check',g.spatial('inertia_check',I0),[1]);check('momentum',g.spatial('momentum',I0,v),I@v)
    check('energy',g.spatial('energy',I0,v),.5*v@I@v);check('energy_invariance',g.spatial('energy',IA,V),.5*v@I@v);check('momentum_covariance',g.spatial('momentum',IA,V),D@I@v)
for m,ic in [(-1,np.eye(3)),(0,np.eye(3)),(1,np.diag([9,1,1])),(1,np.diag([-1,1,1]))]:
    try:g.spatial('inertia',np.r_[m,[0,0,0],ic.ravel()]);raise AssertionError('accepted invalid inertia')
    except GeometryError as e:
        if e.status!=4:raise
        counts['expected_rejection']=counts.get('expected_rejection',0)+1
print(json.dumps({'seed':4309,'scenarios':128,'comparisons':sum(counts.values()),'counts':counts,'max_absolute_errors':errors,'atol':1e-11,'rtol':1e-11},indent=2))

"""Independent GEO-E04--08 oracle; NumPy/SciPy are not operational dependencies."""
import collections
import json
import math
import platform
import numpy as np
import scipy
from scipy.linalg import expm, expm_frechet
from vmar_geoalgspa import GeoAlgSpa, GeometryError, LIE

rng = np.random.default_rng(7312026)
g = GeoAlgSpa()
report = {f'GEO-E{i:02}': {'checks': 0, 'max_abs': 0., 'max_scaled': 0.} for i in range(4, 9)}
seen = set()
cases = collections.Counter()


def native(op, a, b=()):
    seen.add(op)
    return np.asarray(g.lie(op, np.asarray(a).ravel(), np.asarray(b).ravel()))


def check(e, a, b, tol=2e-10):
    a, b = np.asarray(a), np.asarray(b)
    if a.shape != b.shape or not np.all(np.isfinite(a)) or not np.all(np.isfinite(b)):
        raise AssertionError(f'{e}: shape/finitude {a.shape} {b.shape}')
    delta = np.abs(a-b)
    error = float(np.max(delta))
    scaled = float(np.max(delta/(1+np.abs(b))))
    if scaled > tol:
        raise AssertionError(f'{e}: {scaled:.17g} > {tol} native={a} ref={b}')
    r = report[e]; r['checks'] += 1
    r['max_abs'] = max(r['max_abs'], error); r['max_scaled'] = max(r['max_scaled'], scaled)


def skew3(x):
    a,b,c = x
    return np.array([[0,-c,b],[c,0,-a],[-b,a,0.]])


def hat(group, x):
    if group == 'so2':
        return np.array([[0.,-x[0]],[x[0],0.]])
    if group == 'so3':
        return skew3(x)
    if group == 'se2':
        return np.array([[0.,-x[0],x[1]],[x[0],0.,x[2]],[0.,0.,0.]])
    z = np.zeros((4,4)); z[:3,:3] = skew3(x[:3]); z[:3,3] = x[3:]; return z


def vee(group, a):
    if group == 'so2': return np.array([a[1,0]])
    if group == 'se2': return np.array([a[1,0],a[0,2],a[1,2]])
    v = np.array([a[2,1],a[0,2],a[1,0]])
    return v if group == 'so3' else np.r_[v,a[:3,3]]


def mat(group, pose):
    if group == 'so2': return np.array([[pose[0],-pose[1]],[pose[1],pose[0]]])
    if group == 'so3': return pose.reshape(3,3)
    if group == 'se2':
        z = np.eye(3); z[:2,:2] = mat('so2',pose[:2]); z[:2,2] = pose[2:4]; return z
    z = np.eye(4); z[:3,:3] = pose[:9].reshape(3,3); z[:3,3] = pose[9:12]; return z


def ge(group, x, frames=(10,20)):
    return native(group+'_exp', x, frames if group.startswith('se') else ())


def jref(ad, sign):
    n = ad.shape[0]; aug = np.zeros((2*n,2*n)); aug[:n,:n] = sign*ad; aug[:n,n:] = np.eye(n)
    return expm(aug)[:n,n:]


# SPEC-01 boundaries and nonprincipal rotations; J chart includes first singularity.
angles = [0., 1e-15, 1e-10, 1e-6, 1e-4, 9.99e-4, 1e-3, .001001, .25,
          .5, 1., math.pi-1e-10, math.pi, math.pi+1e-10, 2*math.pi-1e-8, 2*math.pi]
for group, n, angdim in [('so2',1,1),('so3',3,3),('se2',3,1),('se3',6,3)]:
    basis = np.eye(n)
    samples = [(a, True) for a in angles] + [(float(rng.uniform(-math.pi,math.pi)),False) for _ in range(48)]
    for angle, edge in samples:
        x = rng.uniform(-3,3,n)
        if edge:
            x[:angdim] = 0; x[0] = angle  # exact boundary of chart, axis aligned
        else:
            axis = rng.normal(size=angdim); x[:angdim] = axis/np.linalg.norm(axis)*angle
        H = hat(group,x); h = H.shape[0]; cases[group] += 1
        check('GEO-E05',native(group+'_hat',x).reshape(h,h),H,0.)
        check('GEO-E05',native(group+'_vee',H),x,0.)
        p = ge(group,x); T = mat(group,p); Tref = expm(H)
        check('GEO-E05',T,Tref)
        xx = native(group+'_log',p)
        check('GEO-E05',mat(group,ge(group,xx)),T)
        if abs(angle) < math.pi-1e-7:
            check('GEO-E05',xx,x)
        d = 2 if group.endswith('2') else 3
        R = T[:d,:d]
        check('GEO-E04',R.T@R,np.eye(d)); check('GEO-E04',np.array([np.linalg.det(R)]),np.ones(1))
        # Matrix commutator and conjugation define ad/Ad independently.
        ad = np.column_stack([vee(group,H@hat(group,y)-hat(group,y)@H) for y in basis])
        check('GEO-E08',native(group+'_ad',x).reshape(n,n),ad)
        Ti = np.linalg.inv(Tref)
        Ad = np.column_stack([vee(group,Tref@hat(group,y)@Ti) for y in basis])
        check('GEO-E08',native(group+'_adjoint',p).reshape(n,n),Ad)
        jl = native(group+'_jl',x).reshape(n,n); jr = native(group+'_jr',x).reshape(n,n)
        check('GEO-E08',jl,jref(ad,1)); check('GEO-E08',jr,jref(ad,-1)); check('GEO-E08',jl,Ad@jr)
        check('GEO-E08',jr,native(group+'_jl',-x).reshape(n,n),0.)
        # Fréchet derivative of exp, calculated by a different algorithm.
        v = rng.normal(size=n); derivative = expm_frechet(H,hat(group,v),compute_expm=False)
        check('GEO-E08',jl@v,vee(group,derivative@Ti))
        check('GEO-E08',jr@v,vee(group,Ti@derivative))
        if group.startswith('se'):
            q = ge(group,rng.uniform(-.5,.5,n),(20,30)); Q = mat(group,q)
            c = native(group+'_compose',p,q); inv = native(group+'_inverse',p)
            check('GEO-E06',mat(group,c),T@Q); check('GEO-E06',mat(group,inv),np.linalg.inv(T))
            check('GEO-E06',mat(group,native(group+'_identity',[10])),np.eye(h),0.)
            check('GEO-E07',c[-2:],np.array([10,30]),0.); check('GEO-E07',inv[-2:],np.array([20,10]),0.)
            pt = rng.normal(size=d); check('GEO-E07',native(group+'_apply',c,pt),(T@Q@np.r_[pt,1])[:d])
            try:
                native(group+'_compose',p,p)
                raise AssertionError('frame mismatch accepted')
            except GeometryError as ex:
                check('GEO-E07',np.array([ex.status]),np.array([3]),0.)
    # Exponential outside principal chart, no assertion of unique log.
    for theta in (3*math.pi, 20., 100.):
        x = rng.uniform(-2,2,n); x[:angdim]=0; x[0]=theta
        p=ge(group,x); check('GEO-E05',mat(group,p),expm(hat(group,x)))
        check('GEO-E05',mat(group,ge(group,native(group+'_log',p))),mat(group,p))
        try:
            native(group+'_jl',x)
            raise AssertionError('out-of-chart Jacobian accepted')
        except GeometryError as ex:
            check('GEO-E08',np.array([ex.status]),np.array([6]),0.)
assert seen == set(LIE), sorted(set(LIE)-seen)
print(json.dumps({'status':'PASS','seed':7312026,'scenarios':dict(cases),'additional_nonprincipal_scenarios':12,'operations_exercised':len(seen),'experiments':report,'total_checks':sum(r['checks'] for r in report.values()),'python':platform.python_version(),'numpy':np.__version__,'scipy':scipy.__version__,'platform':platform.platform(),'note':'Each check compares arrays (not each scalar separately); scaled=max abs(delta)/(1+abs(reference)), tol=2e-10 unless exact. Oracles SciPy expm, expm_frechet and matrix identities. No runtime dependency.'},indent=2))

"""Independent GEO-E11..E14 references: NumPy/SciPy, deterministic seeds.
Each counted comparison is a vector/matrix/scalar assertion, not a component count.
"""
import json, numpy as np
from scipy.linalg import expm
from scipy.spatial.transform import Rotation, Slerp
from scipy.optimize import lsq_linear
from vmar_geoalgspa import GeoAlgSpa, GeometryError, GEOMETRY
G=GeoAlgSpa();rng=np.random.default_rng(4311);counts={};errors={};used=set();rejects={}
def run(op,a,b=()):
    used.add(op);return np.asarray(G.geometry(op,a,b))
def check(name,a,b,atol=1e-10,rtol=1e-10):
    a=np.asarray(a);b=np.asarray(b);err=float(np.max(np.abs(a-b)))
    if a.shape!=b.shape or not np.allclose(a,b,atol=atol,rtol=rtol):raise AssertionError((name,err,a,b))
    counts[name]=counts.get(name,0)+1;errors[name]=max(errors.get(name,0),err)
def reject(op,a,b,status):
    try:run(op,a,b);raise AssertionError((op,'accepted'))
    except GeometryError as e:
        if e.status!=status:raise
        rejects[op]=rejects.get(op,0)+1

def skew(x):
    a,b,c=x;return np.array([[0,-c,b],[c,0,-a],[-b,a,0]])
def hat(x,n):
    if n==2:
        return np.array([[0,-x[0],x[1]],[x[0],0,x[2]],[0,0,0.]])
    H=np.zeros((4,4));H[:3,:3]=skew(x[:3]);H[:3,3]=x[3:];return H
def flat(H):
    n=H.shape[0]-1
    return np.r_[H[0,0],H[1,0],H[:2,2],1,2] if n==2 else np.r_[H[:3,:3].ravel(),H[:3,3],1,2]
def projection(x,a,d,kind):
    dd=d@d
    if kind=='segment' and dd==0:return np.r_[a,0,np.linalg.norm(x-a)],np.zeros((len(a),len(a)))
    t=(x-a)@d/dd; P=np.outer(d,d)/dd
    if kind=='segment':
        J=P if 0<t<1 else np.zeros_like(P);t=np.clip(t,0,1);q=a+t*d
    elif kind=='plane':q=x-t*d;J=np.eye(len(a))-P
    else:q=a+t*d;J=P
    return np.r_[q,t,np.linalg.norm(x-q)],J
for k in range(96):
    for n in (2,3):
        a,x,d,v,c=rng.normal(size=(5,n));
        for kind in ('line','segment','plane'):
            b=np.r_[a,a+d if kind=='segment' else d];ref,j=projection(x,a,d,kind)
            check('E11_project_'+kind+str(n),run('project_'+kind+str(n),x,b),ref)
            native_j=run('jac_'+kind+str(n),x,b).reshape(n,n);check('E13_jac_'+kind+str(n),native_j,j)
            # Analytic oracle vs independently computed central difference on regular points
            h=1e-5;fd=np.column_stack([(projection(x+h*e,a,d,kind)[0][:n]-projection(x-h*e,a,d,kind)[0][:n])/(2*h) for e in np.eye(n)])
            if kind!='segment' or min(abs((x-a)@d/(d@d)),abs((x-a)@d/(d@d)-1))>1e-3:
                check('E13_fd_'+kind+str(n),native_j,fd,atol=2e-9,rtol=2e-9)
        M=np.column_stack((d,-v));param=np.linalg.lstsq(M,c-a,rcond=None)[0];p=a+param[0]*d;q=c+param[1]*v;dist=np.linalg.norm(p-q)
        check('E11_lines'+str(n),run('lines'+str(n),np.r_[a,d],np.r_[c,v]),np.r_[1 if dist<=1e-12*max(1,np.linalg.norm(c-a)) else 4,p,q,dist],atol=2e-9,rtol=2e-9)
        s=lsq_linear(M,c-a,bounds=(0,1),tol=1e-14,lsmr_tol=1e-14,max_iter=200);assert s.success
        p=a+s.x[0]*d;q=c+s.x[1]*v;dist=np.linalg.norm(p-q)
        got=run('segment_pair'+str(n),np.r_[a,a+d],np.r_[c,c+v]);check('E11_segment_distance'+str(n),got[-1],dist,atol=1e-8,rtol=1e-8)
        check('E11_segment_witness'+str(n),np.linalg.norm(got[1:1+n]-got[1+n:1+2*n]),got[-1])
        sin=np.sqrt(max(0,1-(d@v/(np.linalg.norm(d)*np.linalg.norm(v)))**2));check('E12_condition'+str(n),run('line_condition'+str(n),d,v),[sin,2],atol=1e-9,rtol=1e-9)
    a,u,c,n,m=rng.normal(size=(5,3));t=n@(c-a)/(n@u);q=a+t*u
    check('E11_line_plane',run('line_plane3',np.r_[a,u],np.r_[c,n]),np.r_[1,q])
    w=np.cross(n,m);w/=np.linalg.norm(w);z=run('planes3',np.r_[a,n],np.r_[c,m]);check('E11_planes_class',z[0],1);check('E11_planes_residual',np.r_[n@(z[1:4]-a),m@(z[1:4]-c)],np.zeros(2));check('E11_planes_direction',z[4:],w)
    # Rigid interpolation: independently exponentiate prescribed relative twist.
    f=rng.uniform();t0=rng.uniform(-2,2);delta=rng.uniform(-3,3)
    check('E14_so2',run('interp_so2',[np.cos(t0),np.sin(t0)],[np.cos(t0+delta),np.sin(t0+delta),f]),[np.cos(t0+f*delta),np.sin(t0+f*delta)])
    R=Rotation.from_rotvec(rng.normal(size=3));w=rng.normal(size=3);w*=2/ max(2,np.linalg.norm(w));S=R*Rotation.from_rotvec(w)
    ref=(R*Rotation.from_rotvec(f*w)).as_matrix();check('E14_so3',run('interp_so3',R.as_matrix().ravel(),np.r_[S.as_matrix().ravel(),f]),ref.ravel())
    a=R.as_quat();b=S.as_quat();q=run('interp_quat',np.r_[a[3],a[:3]],np.r_[b[3],b[:3],f]);check('E14_quat',Rotation.from_quat(np.r_[q[1:],q[0]]).as_matrix(),ref)
    for n in (2,3):
        size=3 if n==2 else 6;x=rng.normal(size=size);d=rng.normal(size=size);ang=1 if n==2 else 3;d[:ang]*=2/max(2,np.linalg.norm(d[:ang]));A=expm(hat(x,n));B=A@expm(hat(d,n));F=A@expm(hat(f*d,n))
        op='interp_se'+str(n);check('E14_se'+str(n),run(op,flat(A),np.r_[flat(B),f]),flat(F));check('E14_endpoint0_'+str(n),run(op,flat(A),np.r_[flat(B),0]),flat(A));check('E14_endpoint1_'+str(n),run(op,flat(A),np.r_[flat(B),1]),flat(B))
    # Independent analytic action derivative + SciPy exponential perturbations.
    H=expm(hat(rng.normal(size=6),3));R=H[:3,:3];q=H[:3,3];p=rng.normal(size=3);y=R@p+q;dirs=rng.normal(size=(6,9))
    for right in (0,1):
        a=np.r_[flat(H),p,right];J=np.c_[-R@skew(p),R] if right else np.c_[-skew(y),np.eye(3)]
        check('E13_point_jac_'+str(right),run('point_jacobian',a),J.ravel())
        tangent=dirs[:,:6]@J.T+dirs[:,6:]@R.T
        for kdir in (3,6):
            got=run('point_tangents'+str(kdir),a,dirs[:kdir].ravel());check('E13_AD_'+str(kdir)+'_'+str(right),got,np.r_[y,tangent[:kdir].ravel()])
        h=1e-5;fd=[]
        for d in dirs:
            hp=expm(hat(h*d[:6],3));hm=expm(hat(-h*d[:6],3));P=H@hp if right else hp@H;M=H@hm if right else hm@H
            fd.append(((P@np.r_[p+h*d[6:],1])[:3]-(M@np.r_[p-h*d[6:],1])[:3])/(2*h))
        check('E13_point_fd_'+str(right),got[3:].reshape(6,3),fd,atol=2e-8,rtol=2e-8)
# Boundary classification and exact analytic fixtures (not random).
for a,b,z in [([0,0,2,0],[1,-1,1,1],[1,1,0,1,0]),([0,0,2,0],[1,0,3,0],[5,1,0,2,0]),([0,0,2,0],[3,0,4,0],[4,0,0,0,0]),([0,0,2,0],[2,0,4,0],[1,2,0,2,0]),([0,0,0,0],[0,0,1,0],[6,0,0,0,0])]:check('E12_segments2',run('segments2',a,b),z)
for d,code in [([1,0],3),([1,1e-14],7),([0,0],6)]:check('E12_lines2_class',run('lines2',[0,0,1,0],np.r_[0,0,d])[0],code)
check('E12_parallel',run('lines3',[0,0,0,1,0,0],[0,0,2,1,0,0]),[2,0,0,0,0,0,2,2])
check('E12_degenerate_segment',run('project_segment3',[1,2,3],[0]*6),[0,0,0,0,np.sqrt(14)])
for scale in (1e-300,1e300):check('E12_scale',run('project_line3',[1,2,3],[0,0,0,scale,0,0])[[0,1,2,4]],[1,0,0,np.sqrt(13)])
check('E12_line_plane_parallel',run('line_plane3',[0,0,0,1,0,0],[0,0,2,0,0,1])[0],2)
check('E12_plane_coincident',run('planes3',[0,0,0,0,0,1],[1,0,0,0,0,-1])[0],3)
check('E12_segment_pair_overlap',run('segment_pair3',[0,0,0,2,0,0],[1,0,0,3,0,0])[0],5)
check('E12_segment_pair_point',run('segment_pair2',[0,0,0,0],[1,0,2,0]),[6,0,0,1,0,1])
reject('jac_segment2',[0,0],[0,0,1,0],4);reject('project_line3',[1,2,3],[0]*6,4);reject('interp_so2',[1,0],[0,1,1.5],4);reject('interp_se2',[1,0,0,0,1,2],[1,0,0,0,2,3,.5],3);reject('project_plane2',[np.nan,0],[0,0,1,0],2)
assert used==set(GEOMETRY),(set(GEOMETRY)-used)
print(json.dumps({'seed':4311,'random_scenarios':96,'comparisons':sum(counts.values()),'expected_rejections':sum(rejects.values()),'operations_covered':len(used),'counts':counts,'rejections':rejects,'max_absolute_errors':errors,'tolerances':'1e-10 atol/rtol default; 2e-9 lines and projection FD; 1e-8 bounded least squares; 2e-8 point FD'},indent=2))

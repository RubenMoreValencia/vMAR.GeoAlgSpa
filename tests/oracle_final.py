"""Independent final boundary bank, final protocol; expected errors follow the documented API. No native math in references."""
import numpy as np, json
from scipy.linalg import expm
from scipy.spatial.transform import Rotation
from vmar_geoalgspa import GeoAlgSpa, GeometryError
G=GeoAlgSpa(); count={}; error={}; rejects={}
def ck(name,a,b,atol=2e-12,rtol=2e-12):
 a=np.asarray(a); b=np.asarray(b); e=float(np.max(np.abs(a-b)))
 assert a.shape==b.shape and np.all(np.isfinite(a)) and np.allclose(a,b,atol=atol,rtol=rtol),(name,e,a,b)
 count[name]=count.get(name,0)+1;error[name]=max(error.get(name,0),e)
def reject(name,fn,status):
 try: fn();raise AssertionError((name,'accepted'))
 except GeometryError as e: assert e.status==status,(name,e.status);rejects[name]=rejects.get(name,0)+1
def skew(v):
 x,y,z=v;return np.array([[0,-z,y],[z,0,-x],[-y,x,0.]])
def hat(v):
 H=np.zeros((4,4));H[:3,:3]=skew(v[:3]);H[:3,3]=v[3:];return H
def ad(v):
 return np.block([[skew(v[:3]),np.zeros((3,3))],[skew(v[3:]),skew(v[:3])]])
def pack(H,a,b):return np.r_[H[:3,:3].ravel(),H[:3,3],a,b]
# F01: branch at pi: compare rotations, not sign of log at cut.
for axis in (np.array([1.,0,0]),np.array([0,1.,0]),np.array([0,0,1.]),np.array([1.,-2,3])/np.sqrt(14)):
 for angle in (0.,1e-150,1e-12,1e-8,1e-3,np.pi-1e-8,np.pi-1e-12,np.pi,np.pi+1e-12,np.pi+1e-8,2*np.pi):
  w=angle*axis;ref=Rotation.from_rotvec(w).as_matrix();r=np.array(G.lie('so3_exp',w)).reshape(3,3)
  ck('F01_SO3_exp',r,ref);z=G.lie('so3_log',r.ravel());ck('F01_SO3_log_rotation',Rotation.from_rotvec(z).as_matrix(),ref)
  xi=np.r_[w,[.2,-.4,.1]];H=expm(hat(xi));pose=G.lie('se3_exp',xi,[1,2]);ck('F01_SE3_exp',pose,pack(H,1,2));log=G.lie('se3_log',pose);ck('F01_SE3_log_pose',expm(hat(log)),H)
# F02: block exponential independent phi1 and conditioning, including singular 2pi.
conditions=[]
for angle in (0.,1e-12,1e-6,.1,np.pi-1e-8,np.pi,2*np.pi-1e-8,2*np.pi):
 x=np.array([angle,0.,0.,.2,-.3,.5]);A=ad(x)
 for sign,name in ((1,'se3_jl'),(-1,'se3_jr')):
  B=np.zeros((12,12));B[:6,:6]=sign*A;B[:6,6:]=np.eye(6);ref=expm(B)[:6,6:];got=np.array(G.lie(name,x)).reshape(6,6)
  ck('F02_phi1',got,ref);sv=np.linalg.svd(ref,compute_uv=False);conditions.append(dict(angle=float(angle),side=name,sigma_min=float(sv[-1]),sigma_max=float(sv[0])))
reject('F02_beyond_2pi',lambda:G.lie('se3_jl',[2*np.pi+1e-5,0,0,0,0,0]),6)
# F03: point, line and planar mass distributions; scaled units with representable output.
for mass in (1e-120,1.,1e120):
 for ic in (np.zeros((3,3)),np.diag([0.,1,1])*mass,np.diag([1.,1.,2.])*mass,np.eye(3)*mass):
  c=np.array([.25,-.5,1.]);K=skew(c);I=np.block([[ic+mass*K@K.T,mass*K],[mass*K.T,mass*np.eye(3)]])
  got=np.array(G.spatial('inertia',np.r_[mass,c,ic.ravel()])).reshape(6,6)
  ck('F03_inertia_scaled',got/mass,I/mass);ck('F03_check',G.spatial('inertia_check',got.ravel()),[1.]);v=np.arange(1.,7.);ck('F03_energy_scaled',np.array(G.spatial('energy',got.ravel(),v))/mass,[.5*v@(I/mass)@v])
reject('F03_negative_mass',lambda:G.spatial('inertia',np.r_[-1,0,0,0,np.eye(3).ravel()]),4)
# F04: separation of exact parallel, near angular loss and regular; direction rescaling.
for scale in (1e-300,1.,1e300):
 for s in (0.,1e-14,5e-13,2e-12,1e-10,1e-4,1.):
  a=np.array([scale,0.]);b=np.array([scale,scale*s]);sin=s/np.hypot(1,s);cl=0 if s==0 else 1 if sin<=1e-12 else 2
  ck('F04_condition',G.geometry('line_condition2',a,b),[sin,cl],atol=1e-15)
# F05: piecewise segment projection Jacobians, one-sided limits, zero-length case.
for t in (-1.,-1e-10,1e-10,.5,1-1e-10,1+1e-10,2.):
 p=[t,2.,3.];ab=[0,0,0,1,0,0];j=np.diag([float(0<t<1),0,0]);ck('F05_segment_region',np.array(G.geometry('jac_segment3',p,ab)).reshape(3,3),j)
for t in (0.,1.):reject('F05_kink',lambda t=t:G.geometry('jac_segment3',[t,2,3],[0,0,0,1,0,0]),4)
ck('F05_collapsed',G.geometry('jac_segment3',[1,2,3],[0,0,0,0,0,0]),np.zeros(9))
# F06: three-factor FFI near pi with noncommuting rotations; n=16 typed case in C.
for a in (1e-12,.2,np.pi-1e-12,np.pi):
 xs=[np.array([a,0,0,.1,.2,.3]),np.array([0,a,0,-.1,.4,.2]),np.array([0,0,a,.2,-.3,.1])];Hs=[expm(hat(x)) for x in xs];P=Hs[0]@Hs[1]@Hs[2];chain=np.concatenate([pack(H,i+1,i+2) for i,H in enumerate(Hs)])
 ck('F06_compose',G.integration('chain_compose',chain),pack(P,1,4));p=np.array([1.,2.,3.]);J=[]
 for i in range(3):
  for e in np.eye(6):
   M=Hs.copy();M[i]=M[i]@hat(e);J.append((M[0]@M[1]@M[2]@np.r_[p,1])[:3])
 ck('F06_jacobian',np.array(G.integration('chain_jacobian',chain,p)).reshape(3,18),np.array(J).T)
print(json.dumps(dict(status='PASS',comparisons=sum(count.values()),expected_rejections=sum(rejects.values()),counts=count,max_abs_error=error,rejections=rejects,conditioning=conditions),indent=2))

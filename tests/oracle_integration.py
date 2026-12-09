import json,numpy as np
from scipy.linalg import expm
from vmar_geoalgspa import GeoAlgSpa, GeometryError, INTEGRATION
G=GeoAlgSpa();rng=np.random.default_rng(6021);counts={};errs={};used=set();rejects={}
def run(op,a,b=()):
 used.add(op);return np.asarray(G.integration(op,a,b))
def ck(name,a,b,atol=1e-10,rtol=1e-10):
 a=np.asarray(a);b=np.asarray(b);e=float(np.max(np.abs(a-b)))
 assert a.shape==b.shape and np.allclose(a,b,atol=atol,rtol=rtol),(name,e,a,b)
 counts[name]=counts.get(name,0)+1;errs[name]=max(errs.get(name,0),e)
def reject(name,a,b,status):
 try:run(name,a,b);raise AssertionError('accepted invalid input')
 except GeometryError as e:assert e.status==status,(name,e.status);rejects[name]=rejects.get(name,0)+1
def skew(x):
 a,b,c=x;return np.array([[0,-c,b],[c,0,-a],[-b,a,0.]])
def hat(x):
 H=np.zeros((4,4));H[:3,:3]=skew(x[:3]);H[:3,3]=x[3:];return H
def pack(H,i,j):return np.r_[H[:3,:3].ravel(),H[:3,3],i,j]
def ad(H):
 R=H[:3,:3];return np.block([[R,np.zeros((3,3))],[skew(H[:3,3])@R,R]])
def product(H):return H[0]@H[1]@H[2]
def jac(H,p):
 J=[];P=np.r_[p,1.]
 for i in range(3):
  for e in np.eye(6):
   M=[x.copy() for x in H];M[i]=M[i]@hat(e);J.append((product(M)@P)[:3])
 return np.array(J).T
for k in range(128):
 H=[expm(hat(rng.normal(size=6)*.4)) for i in range(3)];a=np.concatenate([pack(h,i+1,i+2) for i,h in enumerate(H)]);T=product(H);p=rng.normal(size=3);y=(T@np.r_[p,1])[:3];J=jac(H,p)
 ck('E15_compose',run('chain_compose',a),pack(T,1,4));ck('E15_apply',run('chain_apply',a,p),y)
 ck('E16_jacobian',run('chain_jacobian',a,p).reshape(3,18),J)
 for q in (3,6):
  d=rng.normal(size=(q,21));ref=J@d[:,:18].T+T[:3,:3]@d[:,18:].T
  z=run('chain_tangents'+str(q),np.r_[a,p],d.ravel());ck('E16_primal'+str(q),z[:3],y);ck('E16_AD'+str(q),z[3:].reshape(q,3),ref.T)
  h=1e-5;fd=[]
  for row in d:
   plus=[M@expm(h*hat(row[6*i:6*i+6])) for i,M in enumerate(H)];minus=[M@expm(-h*hat(row[6*i:6*i+6])) for i,M in enumerate(H)]
   fd.append(((product(plus)@np.r_[p+h*row[18:],1]-product(minus)@np.r_[p-h*row[18:],1])/(2*h))[:3])
  ck('E16_FD'+str(q),z[3:].reshape(q,3),fd,2e-8,2e-8)
 m=1+rng.random();c=rng.normal(size=3)*.2;S=skew(c);I=np.block([[np.eye(3)+m*S@S.T,m*S],[m*S.T,m*np.eye(3)]]);v,f=rng.normal(size=(2,6));X=ad(T);Xi=np.linalg.inv(X);va=X@v;fa=Xi.T@f;IA=Xi.T@I@Xi;z=run('chain_spatial',a,np.r_[v,f,I.ravel()]);ck('E17_motion',z[:6],va);ck('E17_force',z[6:12],fa);ck('E17_inertia',z[12:48].reshape(6,6),IA);ck('E17_momentum',z[48:54],Xi.T@I@v);ck('E17_power',z[54],v@f);ck('E17_energy',z[55],.5*v@I@v)
 s,b=rng.normal(size=(2,3));d=b-s;u=(y-s)@d/(d@d);t=np.clip(u,0,1);q=s+t*d;P=np.outer(d,d)/(d@d) if 0<u<1 else np.zeros((3,3));Jq=P@J;grad=2*(y-q)@(J-Jq)
 z=run('chain_proximity',a,np.r_[p,s,b]);ck('E18_projection',z[:8],np.r_[y,q,t,np.sum((y-q)**2)]);ck('E18_Jq',z[8:62].reshape(3,18),Jq);ck('E18_gradient',z[62:],grad)
# E20 boundaries: identity, frame mismatch, nonfinite, invalid rotation, kink, collapsed segment.
identity=np.concatenate([pack(np.eye(4),i+1,i+2) for i in range(3)]);p=np.array([1.,2.,3.]);ck('E20_identity',run('chain_apply',identity,p),p)
ck('E20_collapsed',run('chain_proximity',identity,np.r_[p,[0,0,0],[0,0,0]])[7],14.)
x=identity.copy();x[27]=99;reject('chain_compose',x,[],3);x=identity.copy();x[0]=np.nan;reject('chain_compose',x,[],2);x=identity.copy();x[0]=2;reject('chain_compose',x,[],4);reject('chain_proximity',identity,[0,1,0,0,0,0,1,0,0],4)
assert used==set(INTEGRATION)
print(json.dumps(dict(status='PASS',seed=6021,scenarios=128,comparisons=sum(counts.values()),expected_rejections=sum(rejects.values()),operations=sorted(used),counts=counts,max_abs_error=errs,rejections=rejects),indent=2))

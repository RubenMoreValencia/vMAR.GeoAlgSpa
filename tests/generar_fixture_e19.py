"""Generate a single shared E19 fixture using integer translations and independent algebra."""
import numpy as np
from pathlib import Path
P=Path(__file__).resolve().parents[1]/'bindings/R/inst/extdata/e19_fixture.txt'
def skew(x):
 a,b,c=x;return np.array([[0,-c,b],[c,0,-a],[-b,a,0.]])
def pack(t,i,j):return np.r_[np.eye(3).ravel(),t,i,j]
x=np.array([1.,2.,3.]);parts=np.diag([1.,2.,3.]);pre=np.cumsum(parts,axis=0);t=pre[-1];y=x+t
poses=np.concatenate([pack(p,i+1,i+2) for i,p in enumerate(parts)])
J=np.column_stack([np.column_stack([-skew(y-p),np.eye(3)]) for p in pre]);V=np.arange(1.,7.);F=V[::-1];I=np.diag([1.,1.,1.,2.,2.,2.]);X=np.block([[np.eye(3),np.zeros((3,3))],[skew(t),np.eye(3)]]);Xi=np.block([[np.eye(3),np.zeros((3,3))],[-skew(t),np.eye(3)]]);IA=Xi.T@I@Xi
va=X@V;fa=Xi.T@F;h=IA@va;s=np.array([-100.,0.,0.]);b=np.array([100.,0.,0.]);q=np.array([y[0],0.,0.]);Jq=np.diag([1.,0.,0.])@J;grad=2*(y-q)@(J-Jq)
rows=[]
def add(id,a,b,out):
 a=np.asarray(a).ravel();b=np.asarray(b).ravel();out=np.asarray(out).ravel();rows.append(' '.join(map(str,[id,len(a),len(b),len(out)]))+' '+' '.join(format(float(x),'.17g') for x in np.r_[a,b,out]))
add(1,poses,[],pack(t,1,4));add(2,poses,x,y);add(3,poses,x,J)
for k,id in [(3,4),(6,5)]:
 D=np.arange(k*21,dtype=float).reshape(k,21)%5-2;add(id,np.r_[poses,x],D,np.r_[y,(J@D[:,:18].T+D[:,18:].T).T.ravel()])
add(6,poses,np.r_[V,F,I.ravel()],np.r_[va,fa,IA.ravel(),h,V@F,.5*V@I@V]);add(7,poses,np.r_[x,s,b],np.r_[y,q,(y[0]+100)/200,np.sum((y-q)**2),Jq.ravel(),grad]);P.write_text('\n'.join(rows)+'\n')

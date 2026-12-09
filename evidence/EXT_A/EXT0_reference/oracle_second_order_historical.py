#!/usr/bin/env python3
"""EXT-0 mathematical reference only. No calls to vMAR; no native PASS claimed."""
import csv, math, numpy as np
from pathlib import Path
rng=np.random.default_rng(20261209)
def skew(x):
 a,b,c=x;return np.array([[0,-c,b],[c,0,-a],[-b,a,0.]])
def hat(x):
 T=np.zeros((4,4));T[:3,:3]=skew(x[:3]);T[:3,3]=x[3:];return T
def vee(T):return np.array([T[2,1],T[0,2],T[1,0],*T[:3,3]])
def adj(T,x):
 R=T[:3,:3];p=T[:3,3];w=R@x[:3];return np.r_[w,R@x[3:]+np.cross(p,w)]
def inv(T):
 U=np.eye(4);U[:3,:3]=T[:3,:3].T;U[:3,3]=-U[:3,:3]@T[:3,3];return U
def cross(x,y):return np.r_[np.cross(x[:3],y[:3]),np.cross(x[:3],y[3:])+np.cross(x[3:],y[:3])]
def rot(a,q):
 K=skew(a);return np.eye(3)+math.sin(q)*K+(1-math.cos(q))*(K@K)
def edge(H,k,axis,q,v,a):
 # Independent explicit derivatives of relative homogeneous transformation.
 X=np.eye(4);D=np.zeros((4,4));DD=D.copy();K=skew(axis)
 if k==1:
  X[:3,:3]=rot(axis,q);D[:3,:3]=v*(K@X[:3,:3]);DD[:3,:3]=a*(K@X[:3,:3])+v*v*(K@K@X[:3,:3])
 elif k==2:X[:3,3]=axis*q;D[:3,3]=axis*v;DD[:3,3]=axis*a
 return H@X,H@D,H@DD
rows=[]
def check(case,metric,x,y):
 x=np.asarray(x);y=np.asarray(y);err=float(np.max(np.abs(x-y),initial=0));scale=max(1.,float(np.max(np.abs(y),initial=0)));tol=2e-10*scale
 rows.append((case,metric,x.size,err,tol,int(err<=tol)))
def run(case,parents,kinds,axes,H,q,v,a,p):
 n=len(parents);root=parents.index(-1);T=[None]*n;D=T.copy();DD=T.copy();V=T.copy();A=T.copy();B=T.copy();T[root]=H[root];D[root]=np.zeros((4,4));DD[root]=D[root].copy();V[root]=np.zeros(6);A[root]=V[root].copy();B[root]=V[root].copy();remaining=set(range(n))-{root}
 while remaining:
  ready=[i for i in remaining if T[parents[i]] is not None]
  if not ready:raise ValueError('topology')
  for i in ready:
   j=parents[i];L,Ld,Ldd=edge(H[i],kinds[i],axes[i],q[i],v[i],a[i]);T[i]=T[j]@L;D[i]=D[j]@L+T[j]@Ld;DD[i]=DD[j]@L+2*D[j]@Ld+T[j]@Ldd
   S=np.r_[axes[i],np.zeros(3)] if kinds[i]==1 else np.r_[np.zeros(3),axes[i]] if kinds[i]==2 else np.zeros(6)
   U=inv(L);V[i]=adj(U,V[j])+S*v[i];A[i]=adj(U,A[j])+S*a[i]+cross(V[i],S*v[i]);B[i]=adj(U,B[j])+cross(V[i],S*v[i]);remaining.remove(i)
 for i in range(n):
  W=inv(T[i]);vb=W@D[i];ab=W@DD[i]-vb@vb;vs=D[i]@W;as_=DD[i]@W-vs@vs
  check(case,'body_twist',V[i],vee(vb));check(case,'body_derivative',A[i],vee(ab));check(case,'spatial_derivative',adj(T[i],A[i]),vee(as_))
  w,u=V[i][:3],V[i][3:];alpha,b=A[i][:3],A[i][3:];point=p[i];acc=T[i][:3,:3]@(b+np.cross(w,u)+np.cross(alpha,point)+np.cross(w,np.cross(w,point)))
  check(case,'point_acceleration',acc,(DD[i]@np.r_[point,1])[:3])
  # Bias ref via direct zero-acceleration homogeneous chain recomputed below.
  if i==root:check(case,'fixed_root',A[i],np.zeros(6))
 # Independent DD with a=0 via homogeneous derivatives.
 Z=[None]*n;Z[root]=np.zeros((4,4));pending=set(range(n))-{root}
 while pending:
  for i in [i for i in pending if Z[parents[i]] is not None]:
   j=parents[i];L,Ld,Ldd=edge(H[i],kinds[i],axes[i],q[i],v[i],0.);Z[i]=Z[j]@L+2*D[j]@Ld+T[j]@Ldd;pending.remove(i)
 for i in range(n):
  vb=inv(T[i])@D[i];check(case,'bias',B[i],vee(inv(T[i])@Z[i]-vb@vb))
 return T,A,B
# Fully extended 2R, zero acceleration and nonzero joint speeds.
H=[np.eye(4) for _ in range(3)];H[2][0,3]=1.5
T,A,B=run('2R_extended',[-1,0,1],[0,1,1],np.array([[0,0,0],[0,0,1],[0,0,1]]),H,[0,0,0],[0,1,2],[0,0,0],np.array([[0,0,0],[0,0,0],[1,0,0]]))
w=np.array([0.,0.,3.]);u=np.array([0.,1.5,0.]);alpha=B[2][:3];b=B[2][3:];p=np.array([1.,0,0]);check('2R_extended','analytic_centripetal',b+np.cross(w,u)+np.cross(alpha,p)+np.cross(w,np.cross(w,p)),[-10.5,0,0])
for n in [1,2,3,8,17,64,256]:
 for shape in ['chain','tree']:
  parents=[-1]+[i-1 if shape=='chain' else (i-1)//2 for i in range(1,n)];kind=[0]+rng.integers(0,3,n-1).tolist();axes=rng.normal(size=(n,3));axes/=np.linalg.norm(axes,axis=1)[:,None];axes[np.array(kind)==0]=0
  H=[]
  for i in range(n):
   h=np.eye(4);a0=rng.normal(size=3);a0/=np.linalg.norm(a0);h[:3,:3]=rot(a0,rng.uniform(-1,1));h[:3,3]=rng.uniform(-.2,.2,3);H.append(h)
  q,v,a=(rng.uniform(-.5,.5,n) for _ in range(3));p=rng.uniform(-.4,.4,(n,3));q[np.array(kind)==0]=0;v[np.array(kind)==0]=0;a[np.array(kind)==0]=0
  perm=rng.permutation(n);index={j:i for i,j in enumerate(perm)}
  run(f'{shape}_{n}',[index[parents[j]] if parents[j]>=0 else -1 for j in perm],[kind[j] for j in perm],axes[perm],[H[j] for j in perm],q[perm],v[perm],a[perm],p[perm])
out=Path(__file__).resolve().parents[1]/'evidence'/'EXT0_reference.csv'
with out.open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['case','metric','components','max_abs_error','tolerance','pass']);w.writerows(rows)
assert all(r[-1] for r in rows)
print(f'EXT-0 independent reference: {len(rows)}/{len(rows)} vector comparisons PASS; {sum(r[2] for r in rows)} scalar components; max_abs_error={max(r[3] for r in rows):.8g}; NumPy={np.__version__}; reference only, not native validation')

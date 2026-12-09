"""Independent NumPy/LAPACK oracle; diagnostic-only or full C chain integration."""
import argparse,csv,math,sys,pathlib
import numpy as np
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
from vmar_cinestart.diagnostic import diagnostic

def run(lib,out,full=False):
 e=Engine.__new__(Engine)
 import ctypes
 e.lib=ctypes.CDLL(lib)
 rng=np.random.default_rng(540);records=[]
 def record(case,op,a,b,tol=2e-9):
  a=np.asarray(a).ravel();b=np.asarray(b).ravel();assert a.shape==b.shape,(case,op,a.shape,b.shape)
  for i,(x,y) in enumerate(zip(a,b)):
   err=0. if x==y else abs(x-y);ok=bool(np.isfinite(err) and err<=tol*max(1.,abs(y)))
   records.append((case,op,i,float(x),float(y),float(err),tol,ok))
 def check(name,J,ts,qs,expected,lam=.03,near=1e-3,atol=1e-12,rtol=1e-10):
  m,n=J.shape;z=rng.normal(size=n);y=rng.normal(size=m);A=ts[:,None]*J*qs[None,:]
  d=diagnostic(e,J,ts,qs,expected,z,y,atol=atol,rtol=rtol,near=near,lam=lam)
  U,s,V=np.linalg.svd(A,full_matrices=False);k=min(m,n);tau=max(atol,rtol*s[0] if k else 0);r=int(np.sum(s>tau));ratio=s[expected-1]/s[0] if expected and s[0]>0 else 0
  classification=2 if r<expected else 3 if r>expected else int(bool(expected and ratio<=near))
  P=U[:,:r]@U[:,:r].T;V0=V[:r];Q=np.eye(n)-V0.T@V0
  plus=(V0.T/s[:r])@U[:,:r].T if r else np.zeros((n,m));damp=(V.T*(s/(s*s+lam*lam)))@U.T
  record(name,'metadata',[d[x] for x in ('rank','expected','task_deficit','nullity','classification','threshold','sigma_max','retained_min','retained_condition','task_condition','log_task_volume','expected_ratio')],[r,expected,m-r,n-r,classification,tau,s[0] if k else 0,s[r-1] if r else 0,s[0]/s[r-1] if r else np.inf,s[0]/s[m-1] if r==m else np.inf,np.log(s).sum() if r==m else -np.inf,ratio])
  record(name,'spectrum',d['sigma'],s)
  uh=np.asarray(d['U']).reshape(m,k);vh=np.asarray(d['Vt']).reshape(k,n);sh=np.asarray(d['sigma']);ph=np.asarray(d['pinv']).reshape(n,m)
  record(name,'reconstruction',(uh*sh)@vh,A);record(name,'left_orthogonal',uh.T@uh,np.eye(k));record(name,'right_orthogonal',vh@vh.T,np.eye(k))
  record(name,'pseudoinverse',ph,plus);record(name,'damping',d['damped'],damp);record(name,'task_projector',d['task_projector'],P);record(name,'null_action',d['null_action'],Q@z);record(name,'task_action',d['task_action'],P@y)
  pp=np.asarray(d['task_projector']);record(name,'projector_idempotence',pp@pp,pp);record(name,'null_retained',V0@np.asarray(d['null_action']),np.zeros(r))
  # MP identities only for the truncated operator.
  Ar=(U[:,:r]*s[:r])@V0;record(name,'penrose',Ar@ph@Ar,Ar);record(name,'penrose_inverse',ph@Ar@ph,ph)
  return d
 for m,n in [(1,0),(3,0),(1,1),(2,2),(3,2),(2,3),(6,6),(6,16),(3,64),(6,255)]:
  for case in range(3):
   J=rng.normal(size=(m,n));ts=np.exp(rng.uniform(-1,1,m));qs=np.exp(rng.uniform(-1,1,n));k=min(m,n)
   if case==1 and k: J[-1,:]=0;J[:, -1]=0
   if case==2:J[:]=0
   check(f'generic/{m}/{n}/{case}',J,ts,qs,k)
 for theta in [0.,1e-5,1e-3,.03,.2,1.,math.pi/2,math.pi]:
  a=.35;b=theta;J=np.array([[-1.5*np.sin(a)-np.sin(a+b),-np.sin(a+b)],[1.5*np.cos(a)+np.cos(a+b),np.cos(a+b)]])
  for lam in [.001,.03,.3]:check(f'2R/{theta}/{lam}',J,np.ones(2),np.ones(2),2,lam)
 # Declared structural limitation, expected rank below available dimension.
 check('structural',np.array([[1.,0.],[0.,1.],[0.,0.]]),np.ones(3),np.ones(2),2)
 for t in [0.,1e-12,1.0001e-12,1e-8]:check(f'threshold/{t}',np.diag([1.,t]),np.ones(2),np.ones(2),2,atol=1e-12,rtol=0.)
 J=np.array([[.2,1.],[-.4,2.]])
 a=check('metric/base',J,np.ones(2),np.ones(2),2);b=check('metric/units',J*np.array([1000.,1.])[:,None],np.array([.001,1.]),np.ones(2),2);record('metric','unit_invariance',a['sigma'],b['sigma'])
 for name,kwargs in [('bad_scale',dict(task_scale=[0,1])),('bad_lambda',dict(lam=0)),('bad_rank',dict(expected=3)),('nonfinite',dict(J=[[1,float('nan')],[0,1]]))]:
  args=dict(J=np.eye(2),task_scale=[1,1],joint_scale=[1,1],expected=2,z=[0,1],y=[1,1]);args.update(kwargs)
  try:diagnostic(e,**args);ok=False
  except ValueError:ok=True
  record(name,'contract',int(ok),1,0)
 if full:
  f=[1,2,3];p=[-1,0,1];kind=[0,1,1];axes=[[0,0,0],[0,0,1],[0,0,1]]
  h=[[1,0,0,0,1,0,0,0,1,0,0,0,1,1],[1,0,0,0,1,0,0,0,1,0,0,0,1,2],[1,0,0,0,1,0,0,0,1,1.5,0,0,2,3]]
  for b in [0.,.001,.1,.5,1.,math.pi/2,math.pi]:
   q=[.35,b];pt=[1,0,0];J=np.asarray(e.jacobians(f,p,kind,axes,h,q,2,pt))[:2,:]
   exact=np.array([[-1.5*np.sin(q[0])-np.sin(sum(q)),-np.sin(sum(q))],[1.5*np.cos(q[0])+np.cos(sum(q)),np.cos(sum(q))]])
   record('chain/'+str(b),'C_jacobian',J,exact);d=check('chain/'+str(b),J,np.ones(2),np.ones(2),2);record('chain/'+str(b),'C_D_spectrum',d['sigma'],np.linalg.svd(exact,compute_uv=False))
  from oracle_diff import jac_ref,ref_model
  from oracle_fk import cases
  for name,f,p,kind,axes,h,q in cases():
   if name not in ('chain/3','tree/3','chain/17','tree/17','chain/64','tree/64','chain/256','tree/256'):continue
   def depth(i):
    d=0
    while p[i]>=0:i=p[i];d+=1
    return d
   target=max(range(len(f)),key=depth);pt=[.2,-.4,.7];ref=ref_model(f,p,kind,axes,h,q)
   J=np.asarray(e.jacobians(f,p,kind,axes,h,q,target,pt));exact=np.asarray(jac_ref(p,kind,axes,ref,target,pt));record(name,'C_jacobian',J,exact)
   for sl in (slice(0,3),slice(3,9),slice(9,15)):
    A=J[sl];B=exact[sl];m,n=A.shape;ts=np.ones(m);qs=np.ones(n)
    ss=np.linalg.svd(B,compute_uv=False);expected=int(np.sum(ss>max(1e-12,1e-10*ss[0]))) if len(ss) else 0
    d=check(f'{name}/{sl.start}',A,ts,qs,expected);record(name,'C_D_spectrum',d['sigma'],ss)
 pathlib.Path(out).parent.mkdir(parents=True,exist_ok=True)
 with open(out,'w',newline='') as f:
  w=csv.writer(f);w.writerow(['case','operation','component','actual','reference','abs_error','relative_atol','pass']);w.writerows(records)
 good=sum(r[-1] for r in records);print(f'Python MP-F4-D {"full C-D" if full else "isolated real NumAlg"}: {good}/{len(records)} PASS');print('max_abs_error=',max(r[5] for r in records));
 if good!=len(records):print('first failures', [r for r in records if not r[-1]][:5]);raise SystemExit(1)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);p.add_argument('--full',action='store_true');a=p.parse_args();run(a.lib,a.out,a.full)

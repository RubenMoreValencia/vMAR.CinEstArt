"""Real native D sweep on analytical planar 2R; no FK needed. Units normalized."""
import sys,pathlib,csv,argparse,math,ctypes
import numpy as np
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
from vmar_cinestart.diagnostic import diagnostic
p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);a=p.parse_args()
e=Engine.__new__(Engine);e.lib=ctypes.CDLL(a.lib)
with open(a.out,'w',newline='') as f:
 w=csv.writer(f);w.writerow(['q2_rad','lambda','rank','classification','sigma_max','sigma_min','condition_task','task_volume','norm_qdot_dls','residual_dls','norm_qdot_pinv','residual_pinv'])
 for b in [0,1e-6,1e-5,.0001,.001,.01,.03,.1,.3,.5,1,math.pi/2,math.pi]:
  J=np.array([[-math.sin(b),-math.sin(b)],[1.5+math.cos(b),math.cos(b)]])
  y=np.array([1.,0.]);z=[0,0]
  for lam in [.001,.01,.1,1.]:
   d=diagnostic(e,J,[1,1],[1,1],2,z,y,lam=lam);x=np.asarray(d['damped'])@y;xp=np.asarray(d['pinv'])@y
   w.writerow([b,lam,d['rank'],d['classification'],*d['sigma'],d['task_condition'],math.exp(d['log_task_volume']),np.linalg.norm(x),np.linalg.norm(J@x-y),np.linalg.norm(xp),np.linalg.norm(J@xp-y)])
print('D real NumAlg regularization sweep: 52 rows')

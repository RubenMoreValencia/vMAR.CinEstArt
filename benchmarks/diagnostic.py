"""End-to-end Python binding to D on normalized generic task matrices."""
import sys,pathlib,csv,argparse,ctypes,time,statistics,platform,hashlib
import numpy as np
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
from vmar_cinestart.diagnostic import diagnostic
p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);p.add_argument('--reps',type=int,default=10);a=p.parse_args();assert a.reps>0
e=Engine.__new__(Engine);e.lib=ctypes.CDLL(a.lib);rng=np.random.default_rng(540);sha=hashlib.sha256(pathlib.Path(a.lib).read_bytes()).hexdigest()
with open(a.out,'w',newline='') as f:
 w=csv.writer(f);w.writerow(['task_rows','nq','reps','median_us','min_us','max_us','platform','library_sha256'])
 for m in [2,3,6]:
  for n in [0,2,16,64,128,255]:
   J=rng.normal(size=(m,n));ts=[1.]*m;qs=[1.]*n;z=[.1]*n;y=[1.]*m
   def call():return diagnostic(e,J,ts,qs,min(m,n),z,y)
   call();t=[]
   for _ in range(a.reps):
    start=time.perf_counter_ns();call();t.append((time.perf_counter_ns()-start)/1000)
   w.writerow([m,n,a.reps,statistics.median(t),min(t),max(t),platform.platform(),sha])
print('Benchmark D written:',a.out)

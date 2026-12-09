import csv,sys,time,statistics
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
e=Engine(sys.argv[1]); rows=[]
for n in [1,16,32,64,128,256]:
 for mode in ['chain','star']:
  f=list(range(1,n+1));p=[-1]+([i-1 for i in range(1,n)] if mode=='chain' else [0]*(n-1)); k=[0]+[1]*(n-1)
  t=[]
  for _ in range(100):
   a=time.perf_counter_ns();r=e.topology(f,p,k);t.append(time.perf_counter_ns()-a);assert r['nq']==n-1
  rows.append((n,mode,100,statistics.median(t),min(t),max(t)))
with open(sys.argv[2],'w',newline='') as f:
 w=csv.writer(f);w.writerow(['bodies','shape','repetitions','median_ns','min_ns','max_ns']);w.writerows(rows)

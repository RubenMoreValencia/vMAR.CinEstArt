"""End-to-end Python/native timings (including binding, FK and validation).
No extrapolation of C-only cost. Binary and machine recorded in CSV.
"""
import argparse,csv,statistics,time,sys,platform,hashlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine

def main():
 p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);p.add_argument('--reps',type=int,default=10);a=p.parse_args();assert a.reps>0
 e=Engine(a.lib);I=[1.,0,0,0,1,0,0,0,1];sha=hashlib.sha256(Path(a.lib).read_bytes()).hexdigest()
 with open(a.out,'w',newline='') as f:
  w=csv.writer(f);w.writerow(['bodies','nq','shape','depth','leaves','operation','directions','reps','median_us','min_us','max_us','platform','library_sha256'])
  for n in (1,16,17,64,128,256):
   for shape in ('chain','tree'):
    par=[-1]+[(i-1 if shape=='chain' else (i-1)//2) for i in range(1,n)];depth=[0]*n
    for i in range(1,n):depth[i]=depth[par[i]]+1
    target=max(range(n),key=depth.__getitem__);leaves=n-len(set(par[1:]));k=[0]+[1 if i%3 else 2 for i in range(1,n)];axes=[[0,0,0]]+[[0,0,1] if k[i]==1 else [1,0,0] for i in range(1,n)]
    home=[I+[0,0,0,1,1]]+[I+[.02,0,0,par[i]+1,i+1] for i in range(1,n)];q=[.03]*(n-1);v=[.05]*(n-1);model=(list(range(1,n+1)),par,k,axes,home,q);pt=[.2,.1,.3]
    ops=[('fk',0,lambda:e.fk(*model)),('jacobians',0,lambda:e.jacobians(*model,target,pt)),('velocities',1,lambda:e.velocities(*model,v))]
    for nd in (1,8,16,32):
     D=[[.05*((i+j)%3-1) for j in range(nd)] for i in range(n-1)]
     ops.append(('tangents',nd,lambda D=D,nd=nd:e.tangents(*model,target,pt,D,nd)))
    for op,nd,fun in ops:
     fun();timings=[]
     for _ in range(a.reps):t=time.perf_counter_ns();fun();timings.append((time.perf_counter_ns()-t)/1000)
     w.writerow([n,n-1,shape,depth[target],leaves,op,nd,a.reps,statistics.median(timings),min(timings),max(timings),platform.platform(),sha])
 print('Benchmark C written:',a.out)
if __name__=='__main__':main()

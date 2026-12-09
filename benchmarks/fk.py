"""Native FK timings include Python conversion overhead; no scientific superiority claim."""
import argparse,csv,time,sys,statistics
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);args=p.parse_args();e=Engine(args.lib);I=[1,0,0,0,1,0,0,0,1]
with open(args.out,'w',newline='') as f:
 w=csv.writer(f);w.writerow(['bodies','shape','reps','median_us_including_binding','min_us','max_us'])
 for n in (1,16,17,64,128,256):
  for shape in ('chain','tree'):
   parents=[-1]+[(i-1 if shape=='chain' else (i-1)//2) for i in range(1,n)];k=[0]+[1]*(n-1);a=[[0,0,0]]+[[0,0,1]]*(n-1);h=[I+[0,0,0,1,1]]+[I+[.02,0,0,parents[i]+1,i+1] for i in range(1,n)];q=[.03]*(n-1);args0=(list(range(1,n+1)),parents,k,a,h,q)
   for _ in range(3):e.fk(*args0)
   times=[]
   for _ in range(30):t=time.perf_counter_ns();e.fk(*args0);times.append((time.perf_counter_ns()-t)/1000)
   w.writerow([n,shape,len(times),statistics.median(times),min(times),max(times)])

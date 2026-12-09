#!/usr/bin/env python3
"""Full native call including model packing, topology/FK, propagation and unpacking.
No prepared model is implemented; no separate propagation-only timing claimed."""
import argparse,csv,hashlib,platform,statistics,time,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'reference'))
from oracle_fk import cases,Engine
from vmar_cinestart.second_order import motion2

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--lib',required=True);ap.add_argument('--out',required=True);ap.add_argument('--reps',type=int,default=20);x=ap.parse_args();assert x.reps>=1
 eng=Engine(x.lib);sha=hashlib.sha256(Path(x.lib).read_bytes()).hexdigest();rows=[]
 for name,f,par,k,ax,h,q in cases():
  if name.startswith('2R/') or len(f) not in (1,16,64,128,256):continue
  v=[.2]*len(q);a=[-.1]*len(q);motion2(eng,f,par,k,ax,h,q,v,a);times=[]
  for _ in range(x.reps):
   t=time.perf_counter_ns();motion2(eng,f,par,k,ax,h,q,v,a);times.append((time.perf_counter_ns()-t)/1000)
  times.sort();p95=times[max(0,(__import__('math').ceil(.95*len(times))-1))];rows.append([name,len(f),len(q),x.reps,statistics.median(times),p95,min(times),max(times),platform.platform(),sha])
 with open(x.out,'w',newline='') as file:
  w=csv.writer(file);w.writerow(['case','bodies','nq','reps','median_us','p95_us','min_us','max_us','platform','library_sha256']);w.writerows(rows)
 print(f'EXT-A benchmark: {len(rows)} conditions x {x.reps} repetitions; full call, no real-time certification')
if __name__=='__main__':main()

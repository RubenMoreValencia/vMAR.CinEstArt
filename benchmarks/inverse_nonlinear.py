#!/usr/bin/env python3
"""Paired nonlinear IK benchmark. Known reachable targets; retain nonconvergence."""
import argparse,csv,math,statistics,time,hashlib,platform,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"bindings/python"))
from vmar_cinestart import Engine
from vmar_cinestart.inverse import config,ik
I=[1,0,0,0,1,0,0,0,1]
def rot(axis,x):
 c,s=math.cos(x),math.sin(x)
 return [[1,0,0,0,c,-s,0,s,c],[c,0,s,0,1,0,-s,0,c],[c,-s,0,s,c,0,0,0,1]][axis]
def mm(a,b):return [sum(a[3*i+k]*b[3*k+j] for k in range(3)) for i in range(3) for j in range(3)]
def xy(q):return [1.5*math.cos(q[0])+math.cos(sum(q[:2])),1.5*math.sin(q[0])+math.sin(sum(q[:2])),0.]
def main():
 p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);p.add_argument('--reps',type=int,default=10);a=p.parse_args();assert a.reps>=1
 eng=Engine(a.lib);rows=[];sha=hashlib.sha256(Path(a.lib).read_bytes()).hexdigest()
 f=[1,2,3];par=[-1,0,1];k=[0,1,1];ax=[[0,0,0],[0,0,1],[0,0,1]];h=[I+[0,0,0,1,1],I+[0,0,0,1,2],I+[1.5,0,0,2,3]]
 cases=[]
 for name,q0,goal in [('2R_regular',[.1,.4],xy([.6,1.])),('2R_near',[0,.001],[2,0,0]),('2R_escape',[0,0],[2,0,0])]:
  cases.append((name,f,par,k,ax,h,2,3,[1,0,0],goal,I,q0,2,2))
 f4=f+[4];p4=par+[2];h4=h+[I+[0,0,0,3,4]]
 R=mm(mm(rot(0,.4),rot(1,-.35)),rot(2,.7));cases.append(('3R_orientation',f4,p4,[0,1,1,1],[[0,0,0],[1,0,0],[0,1,0],[0,0,1]],h4,3,8,[0,0,0],[0,0,0],R,[.1,.1,-.1],3,3))
 truth=[.4,.8,.25];goal=xy(truth);goal[2]=truth[2];cases.append(('RRP_pose',f4,p4,[0,1,1,2],ax+[[0,0,1]],h4,3,15,[1,0,0],goal,rot(2,1.2),[.1,.5,0],3,6))
 for name,f,par,k,ax,h,target,mask,point,goal,R,q0,rank,m in cases:
  n=len(q0)
  for strategy in range(3):
   cfg=config(rank,strategy=strategy);times=[];results=[]
   def run():return ik(eng,f,par,k,ax,h,target,mask,point,goal,R,q0,[-3]*n,[3]*n,[1]*m,[1]*n,[0]*n,cfg)
   run()
   for _ in range(a.reps):
    start=time.perf_counter_ns();x=run();times.append((time.perf_counter_ns()-start)/1000);results.append(x)
   rows.append(dict(case=name,strategy=strategy,reps=a.reps,median_us=statistics.median(times),min_us=min(times),max_us=max(times),reached=sum(x['reason']=='reached' for x in results),stalled=sum(x['reason']=='stalled' for x in results),iteration_limit=sum(x['reason']=='iteration_limit' for x in results),median_iterations=statistics.median(x['iterations'] for x in results),median_evaluations=statistics.median(x['evaluations'] for x in results),max_final_norm=max(x['final_norm'] for x in results),median_path=statistics.median(x['path_length'] for x in results),platform=platform.platform(),library_sha256=sha))
 out=Path(a.out);out.parent.mkdir(parents=True,exist_ok=True)
 with out.open('w',newline='') as fp:wr=csv.DictWriter(fp,fieldnames=rows[0]);wr.writeheader();wr.writerows(rows)
 print(f'Nonlinear benchmark: {len(rows)} conditions x {a.reps}; inspect convergence, no universal performance claim')
if __name__=='__main__':main()

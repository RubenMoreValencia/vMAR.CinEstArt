#!/usr/bin/env python3
"""Full IK pipeline benchmark: prismatic chain/tree, known target, one-dimensional task.
Timing includes Python transport, C23 FK/J/D/IK and allocations. No realtime guarantee."""
import argparse,csv,sys,time,statistics,platform,hashlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
from vmar_cinestart.inverse import ik,config

def main():
    p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);p.add_argument('--reps',type=int,default=10);a=p.parse_args();eng=Engine(a.lib);rows=[];ident=[1,0,0,0,1,0,0,0,1];sha=hashlib.sha256(Path(a.lib).read_bytes()).hexdigest()
    for n in (1,16,17,64,128,256):
        for shape in ('chain','tree'):
            f=list(range(1,n+1));par=[-1]+[i-1 if shape=='chain' else (i-1)//2 for i in range(1,n)];k=[0]+[2]*(n-1);ax=[[0,0,0]]+[[1,0,0]]*(n-1);home=[ident+[0,0,0,1,1]]+[ident+[0,0,0,par[i]+1,i+1] for i in range(1,n)];nq=n-1;goal=.1 if nq else 0.;cfg=config(int(bool(nq)),strategy=0,max_iterations=10,escape_step=0)
            def run():return ik(eng,f,par,k,ax,home,n-1,1,[0,0,0],[goal,0,0],ident,[0]*nq,[-1]*nq,[1]*nq,[1],[1]*nq,[0]*nq,cfg)
            run();times=[];iters=[];terms=[];errors=[]
            for _ in range(a.reps):
                t=time.perf_counter_ns();r=run();times.append((time.perf_counter_ns()-t)/1000);iters.append(r['iterations']);terms.append(r['termination']);errors.append(r['final_norm'])
            rows.append(dict(bodies=n,nq=nq,shape=shape,reps=a.reps,median_us=statistics.median(times),min_us=min(times),max_us=max(times),median_iterations=statistics.median(iters),reached=sum(t==0 for t in terms),max_final_norm=max(errors),platform=platform.platform(),library_sha256=sha))
    path=Path(a.out);path.parent.mkdir(parents=True,exist_ok=True)
    with path.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=rows[0].keys());w.writeheader();w.writerows(rows)
    if any(r['reached']!=a.reps for r in rows):raise SystemExit('benchmark target not reached in all known linear cases; inspect CSV')
    print(f'Benchmark E written: {path}; {len(rows)} conditions x {a.reps} repetitions')
if __name__=='__main__':main()

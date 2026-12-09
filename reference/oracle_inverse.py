#!/usr/bin/env python3
"""Paired deterministic experiments; isolated mode exercises native solver with independent analytic callback.
Full mode uses native articulated IK instead; reference FK remains analytic and independent."""
import argparse,ctypes as C,csv,math,random,sys,time
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine,D,I,PD,PI,_doubles
from vmar_cinestart.inverse import config,ik,_size,_unpack
CB=C.CFUNCTYPE(I,C.c_void_p,PD,PD,PD)
ID=[1,0,0,0,1,0,0,0,1]
F=[1,2,3];P=[-1,0,1];K=[0,1,1];AX=[[0,0,0],[0,0,1],[0,0,1]]
H=[ID+[0,0,0,1,1],ID+[0,0,0,1,2],ID+[1.5,0,0,2,3]]
def xy(q):a,b=q;return [1.5*math.cos(a)+math.cos(a+b),1.5*math.sin(a)+math.sin(a+b)]
def analytic(q):a,b=q;return [-1.5*math.sin(a)-math.sin(a+b),-math.sin(a+b),1.5*math.cos(a)+math.cos(a+b),math.cos(a+b)]
def isolated(lib,goal,q0,lo,hi,qs,post,cfg):
    @CB
    def cb(ctx,q,e,j):
        pred=xy([q[0],q[1]])
        for i in range(2):e[i]=goal[i]-pred[i]
        if j:
            for i,x in enumerate(analytic([q[0],q[1]])):j[i]=x
        return 0
    cap=_size(lib,2,2,cfg);out=(D*cap)();na=I();fn=lib.vmar_cin_inverse
    fn.argtypes=[C.c_size_t,C.c_size_t,CB,C.c_void_p,PD,PD,PD,PD,PD,PD,PD,PD,C.c_size_t,PI];fn.restype=I
    args=[_doubles(v,len(v)) for v in (q0,lo,hi,[1,1],qs,post,cfg)]
    s=fn(2,2,cb,None,*args,out,cap,C.byref(na))
    if s:raise RuntimeError(f'isolated {s}; NumAlg {na.value}')
    return _unpack(out,2,2)

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--lib',required=True);ap.add_argument('--out',required=True);ap.add_argument('--full',action='store_true');args=ap.parse_args()
    lib=C.CDLL(args.lib);eng=Engine(args.lib) if args.full else None;records=[];summary=[];rng=random.Random(560)
    def check(case,op,actual,reference,tol=1e-9):
        err=abs(float(actual)-float(reference));ok=math.isfinite(err) and err<=tol*max(1,abs(reference));records.append(dict(case=case,operation=op,actual=actual,reference=reference,error=err,pass_=int(ok)))
    def solve(goal,q0,cfg,lo=(-6.3,-6.3),hi=(6.3,6.3),qs=(1,1),post=(0,0)):
        if eng:return ik(eng,F,P,K,AX,H,2,3,[1,0,0],list(goal)+[0],ID,q0,lo,hi,[1,1],qs,post,cfg)
        return isolated(lib,goal,q0,lo,hi,qs,post,cfg)
    def audit(case,goal,q0,cfg,expected=None,lo=(-6.3,-6.3),hi=(6.3,6.3),qs=(1,1),post=(0,0)):
        t=time.perf_counter_ns();r=solve(goal,q0,cfg,lo,hi,qs,post);elapsed=(time.perf_counter_ns()-t)/1e6
        y=xy(r['q']);e=[goal[i]-y[i] for i in range(2)];norm=math.hypot(*e);initial=math.hypot(*(goal[i]-xy(q0)[i] for i in range(2)))
        check(case,'residual_norm',r['final_norm'],norm);check(case,'initial_norm',r['initial_norm'],initial);check(case,'termination_consistent',int((norm<=cfg[9]+1e-14)==(r['termination']==0)),1,0)
        if expected is not None:check(case,'expected_termination',r['termination'],expected,0)
        for i in range(2):check(case,'residual_component',r['residual'][i],e[i]);check(case,'box',int(lo[i]<=r['q'][i]<=hi[i]),1,0)
        tr=r['trace'];check(case,'trace_length',len(tr),r['iterations']+1,0);check(case,'trace_final',tr[-1]['norm'],norm)
        for prev,cur in zip(tr,tr[1:]):check(case,'monotone',int(cur['norm']<prev['norm']),1,0);check(case,'step_radius',int(cur['step']<=cfg[11]+1e-12),1,0)
        if r['termination']==0:check(case,'analytic_goal',norm,0,cfg[9]+1e-14)
        summary.append(dict(case=case,strategy=int(cfg[0]),escape_step=cfg[13],lambda_min=cfg[7],lambda_max=cfg[8],initial_q1=q0[0],initial_q2=q0[1],goal_x=goal[0],goal_y=goal[1],termination=r['reason'],iterations=int(r['iterations']),evaluations=int(r['evaluations']),initial_norm=initial,final_norm=norm,final_q1=r['q'][0],final_q2=r['q'][1],rank=int(r['rank']),classification=int(r['classification']),escapes=int(r['escapes']),path_length=r['path_length'],time_ms=elapsed))
        return r
    # Paired same target, start and parameters except strategy. Near-target cases
    # have known attainable configurations; separate hard starts retain all outcomes.
    for i in range(30):
        truth=[rng.uniform(-1.2,1.2),rng.uniform(.45,1.8)];goal=xy(truth);q0=[truth[j]+rng.uniform(-.2,.2) for j in range(2)]
        for st in range(3):audit(f'local/{i}/{st}',goal,q0,config(2,strategy=st),0)
    for i in range(12):
        truth=[rng.uniform(-2,2),rng.uniform(-2,2)];goal=xy(truth);q0=[rng.uniform(-3,3),rng.uniform(-3,3)]
        for st in range(3):audit(f'hard/{i}/{st}',goal,q0,config(2,strategy=st,max_iterations=100))
    for st in range(3):
        r=audit(f'singular/{st}/off',[2,0],[0,0],config(2,strategy=st,escape_step=0),1);check(f'singular/{st}/off','no_escape',r['escapes'],0,0)
        r=audit(f'singular/{st}/on',[2,0],[0,0],config(2,strategy=st,escape_step=.3),0);check(f'singular/{st}/on','escape_used',int(r['escapes']>0),1,0)
        audit(f'outside/{st}',[3,0],[0,0],config(2,strategy=st),1)
    for sign in [-1,1]:audit(f'multiple/{sign}',[1.7,0],[0,sign*.9],config(2),0)
    audit('iteration_limit',[1,1],[.1,.2],config(2,max_iterations=1),2)
    audit('blocked',[1,1],[0,0],config(2),1,lo=(0,0),hi=(0,0))
    for lam in [.0001,.001,.01,.1]:
        for radius in [.05,.3,.8]:audit(f'param/{lam}/{radius}',[2,0],[0,0],config(2,strategy=1,lambda_min=lam,lambda_max=lam,escape_step=radius,max_iterations=100))
    if eng:
        # Independent 3R noncommuting orientation and mixed RRP pose reference.
        import numpy as np
        def rot(axis,t):
            c,s=math.cos(t),math.sin(t)
            return np.array([[[1,0,0],[0,c,-s],[0,s,c]],[[c,0,s],[0,1,0],[-s,0,c]],[[c,-s,0],[s,c,0],[0,0,1]]][axis])
        f=[1,2,3,4];p=[-1,0,1,2];h=H+[ID+[0,0,0,3,4]]
        for i in range(10):
            q=[rng.uniform(-.7,.7) for _ in range(3)];R=rot(0,q[0])@rot(1,q[1])@rot(2,q[2]);r=ik(eng,f,p,[0,1,1,1],[[0,0,0],[1,0,0],[0,1,0],[0,0,1]],h,3,8,[0,0,0],[0,0,0],R.flatten(),[.1,-.2,.3],[-3]*3,[3]*3,[1]*3,[1]*3,[0]*3,config(3));check(f'orientation/{i}','termination',r['termination'],0,0);rr=rot(0,r['q'][0])@rot(1,r['q'][1])@rot(2,r['q'][2]);
            for a,b in zip(rr.flatten(),R.flatten()):check(f'orientation/{i}','rotation_matrix',a,b,2e-9)
            q=[rng.uniform(-.5,.5),rng.uniform(.4,1),rng.uniform(-.5,.5)];goal=xy(q[:2])+[q[2]];R=rot(2,q[0]+q[1]);r=ik(eng,f,p,[0,1,1,2],AX+[[0,0,1]],h,3,15,[1,0,0],goal,R.flatten(),[.1,.5,0],[-3]*3,[3]*3,[1]*6,[1]*3,[0]*3,config(3));check(f'pose/{i}','termination',r['termination'],0,0)
            for a,b in zip(xy(r['q'][:2])+[r['q'][2]],goal):check(f'pose/{i}','point',a,b,2e-9)
            for a,b in zip(rot(2,sum(r['q'][:2])).flatten(),R.flatten()):check(f'pose/{i}','rotation_matrix',a,b,2e-9)
    out=Path(args.out);out.parent.mkdir(parents=True,exist_ok=True)
    for path,rows in [(out,records),(out.with_name(out.stem+'_cases.csv'),summary)]:
        with path.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=rows[0].keys());w.writeheader();w.writerows(rows)
    failed=[r for r in records if not r['pass_']];print(f'Python MP-F4-E {"full articulated" if eng else "isolated analytic callback"}: {len(records)-len(failed)}/{len(records)} PASS; cases={len(summary)}');print('termination counts:',{k:sum(r['termination']==k for r in summary) for k in ('reached','stalled','iteration_limit')});
    if failed:print(failed[:8]);raise SystemExit(1)
if __name__=='__main__':main()

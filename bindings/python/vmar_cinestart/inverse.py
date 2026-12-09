"""Native inverse solver. No numerical fallback. Diagnostic termination is not an exception."""
import ctypes as C
from operator import index
from . import I,D,PI,PD,_ints,_doubles

TERMINATION={0:'reached',1:'stalled',2:'iteration_limit'}

def config(expected, strategy=2, max_iterations=150, max_backtracks=20, atol=1e-12, rtol=1e-10, near=1e-3, lambda_min=.001, lambda_max=.1, residual_tol=1e-9, step_tol=1e-13, max_step=.5, beta_posture=0., escape_step=.3):
    return [strategy,max_iterations,max_backtracks,expected,atol,rtol,near,lambda_min,lambda_max,residual_tol,step_tol,max_step,beta_posture,escape_step]

def _size(lib,m,n,cfg):
    if len(cfg)!=14 or not float(cfg[1]).is_integer():raise ValueError('configuration')
    f=lib.vmar_cin_inverse_size;f.argtypes=[C.c_size_t]*3;f.restype=C.c_size_t
    cap=f(m,n,int(cfg[1]));
    if not cap:raise ValueError('dimensions or iteration budget')
    return cap

def _unpack(out,m,n):
    names='termination iterations evaluations initial_norm final_norm rank classification sigma_max retained_min lambda_final escapes path_length'.split()
    r=dict(zip(names,out[:12]));r['reason']=TERMINATION[int(r['termination'])];r['q']=list(out[12:12+n]);r['residual']=list(out[12+n:12+n+m]);p=12+n+m
    keys='iteration norm step rank classification lambda kind evaluations'.split()
    r['trace']=[dict(zip(keys,out[p+8*i:p+8*i+8])) for i in range(int(r['iterations'])+1)]
    return r

def ik(engine, frames, parents, kinds, axes, home, target, mask, point, goal, goal_R, q0, lower, upper, task_scale, joint_scale, posture, cfg):
    f,par,k=map(_ints,(frames,parents,kinds));n=len(f);nq=len(q0);m=len(task_scale);mask=index(mask);target=index(target)
    if not 1<=n<=256 or len(par)!=n or len(k)!=n or not 0<=target<n or not 1<=mask<=15 or m!=(mask&7).bit_count()+3*bool(mask&8):raise ValueError('model/task dimensions')
    a=_doubles([x for row in axes for x in _doubles(row,3)],3*n);h=_doubles([x for row in home for x in _doubles(row,14)],14*n)
    task=_doubles(list(_doubles(point,3))+list(_doubles(goal,3))+list(_doubles(goal_R,9)),15)
    params=_doubles([x for v in (q0,lower,upper,joint_scale,posture) for x in _doubles(v,nq)],5*nq);ts=_doubles(task_scale,m);conf=_doubles(cfg,14)
    cap=_size(engine.lib,m,nq,cfg);out=(D*cap)();bad=I(-1);geo=I();na=I();status=I()
    fn=engine.lib.vmar_cin_ik_bridge;fn.argtypes=[PI,PI,PI,PI,PD,PI,PD,PI,PI,PI,PD,PI,PD,PI,PI,PD,PI,PD,PI,PD,PI,PI,PI,PI,PI];fn.restype=None
    ints=[I(x) for x in (n,3*n,14*n,target,mask,15,5*nq,nq,m,14,cap)]
    N,ac,hc,t,ms,tc,pc,qc,M,cc,oc=map(C.byref,ints)
    fn(N,f,par,k,a,ac,h,hc,t,ms,task,tc,params,pc,qc,ts,M,conf,cc,out,oc,C.byref(bad),C.byref(geo),C.byref(na),C.byref(status))
    if status.value:raise ValueError(f'CinEstArt {status.value}; body {bad.value}; GeoAlgSpa {geo.value}; NumAlg {na.value}')
    return _unpack(out,m,nq)

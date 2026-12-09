"""Native spectral diagnostic. All outputs use normalized task/joint coordinates."""
import ctypes as C
from operator import index
from . import I,D,PI,PD,_doubles

def diagnostic(engine, J, task_scale, joint_scale, expected, z, y, *, atol=1e-12, rtol=1e-10, near=1e-3, lam=.01):
    rows=[list(row) for row in J];m=len(rows);n=len(joint_scale);k=min(m,n)
    expected=index(expected)
    if not 1<=m<=6 or not 0<=n<=255 or not 0<=expected<=k or any(len(row)!=n for row in rows):raise ValueError('dimensions')
    j=_doubles([x for row in rows for x in row],m*n);ts=_doubles(task_scale,m);qs=_doubles(joint_scale,n);zz=_doubles(z,n);yy=_doubles(y,m)
    size=engine.lib.vmar_cin_diagnostic_size;size.argtypes=[C.c_size_t,C.c_size_t];size.restype=C.c_size_t
    count=size(m,n);out=(D*count)();status=I();detail=I();cfg=(D*4)(atol,rtol,near,lam)
    fn=engine.lib.vmar_cin_diagnostic_bridge;fn.argtypes=[PI,PI,PD,PI,PD,PI,PD,PI,PI,PD,PD,PI,PD,PI,PD,PI,PI,PI];fn.restype=None
    ints=[I(x) for x in (m,n,m*n,m,n,expected,n,m,count)]
    a,b,c,d,e,f,g,h,i=map(C.byref,ints)
    fn(a,b,j,c,ts,d,qs,e,f,cfg,zz,g,yy,h,out,i,C.byref(status),C.byref(detail))
    if status.value:raise ValueError(f'CinEstArt {status.value}; NumAlg {detail.value}')
    names='rank expected task_deficit nullity classification threshold sigma_max retained_min retained_condition task_condition log_task_volume expected_ratio reconstruction orth_left orth_right'.split()
    result=dict(zip(names,out[:15]));p=15
    def take(length):
        nonlocal p
        v=list(out[p:p+length]);p+=length;return v
    def matrix(r,c):
        v=take(r*c);return [v[i*c:(i+1)*c] for i in range(r)]
    result.update(sigma=take(k),U=matrix(m,k),Vt=matrix(k,n),pinv=matrix(n,m),damped=matrix(n,m),task_projector=matrix(m,m),null_action=take(n),task_action=take(m))
    assert p==count
    return result

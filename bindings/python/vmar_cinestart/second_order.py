"""C23 second-order kinematics. No NumPy dependency or mathematical fallback."""
import ctypes as C
from . import I,D,PI,PD,_ints,_doubles

def motion2(engine,frames,parents,kinds,axes,home,q,v,a):
    f,par,k=map(_ints,(frames,parents,kinds)); n=len(f); nq=len(q)
    if not 1<=n<=256 or len(par)!=n or len(k)!=n or not 0<=nq<=255: raise ValueError('model dimensions')
    axes=_doubles([x for row in axes for x in _doubles(row,3)],3*n)
    home=_doubles([x for row in home for x in _doubles(row,14)],14*n)
    q,v,a=(_doubles(x,nq) for x in (q,v,a)); out=(D*(32*n))()
    ints=[I(x) for x in (n,3*n,14*n,nq,nq,nq,32*n,-1,0,0,0)]
    N,ac,hc,qc,vc,alc,oc,body,geo,na,status=ints
    fn=engine.lib.vmar_cin_motion2_bridge
    fn.argtypes=[PI,PI,PI,PI,PD,PI,PD,PI,PD,PI,PD,PI,PD,PI,PD,PI,PI,PI,PI,PI];fn.restype=None
    fn(C.byref(N),f,par,k,axes,C.byref(ac),home,C.byref(hc),q,C.byref(qc),v,C.byref(vc),a,C.byref(alc),out,C.byref(oc),C.byref(body),C.byref(geo),C.byref(na),C.byref(status))
    if status.value: raise ValueError(f'CinEstArt {status.value}; body {body.value}; GeoAlgSpa {geo.value}; NumAlg {na.value}')
    rows=[list(out[32*i:32*i+32]) for i in range(n)]
    return dict(pose=[r[:14] for r in rows],velocity=[r[14:20] for r in rows],acceleration=[r[20:26] for r in rows],bias=[r[26:32] for r in rows])

def point_acceleration(engine,pose,v,a,p):
    out=(D*6)();geo=I();na=I();status=I()
    fn=engine.lib.vmar_cin_point_acceleration_bridge;fn.argtypes=[PD]*5+[PI]*3;fn.restype=None
    fn(_doubles(pose,14),_doubles(v,6),_doubles(a,6),_doubles(p,3),out,C.byref(geo),C.byref(na),C.byref(status))
    if status.value:raise ValueError(f'CinEstArt {status.value}; GeoAlgSpa {geo.value}; NumAlg {na.value}')
    return dict(velocity=list(out[:3]),acceleration=list(out[3:]))

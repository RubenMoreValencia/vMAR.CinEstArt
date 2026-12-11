"""Native ctypes binding; no mathematical fallback."""
import ctypes as C
import os
from operator import index
I=C.c_int; D=C.c_double; PI=C.POINTER(I); PD=C.POINTER(D)
def _ints(xs):
    vals=[index(x) for x in xs]
    if any(not -(2**31)<=x<2**31 for x in vals): raise ValueError('int32 range')
    return (I*len(vals))(*vals)
def _doubles(xs,n):
    vals=list(xs)
    if len(vals)!=n: raise ValueError(f'expected {n} values')
    return (D*n)(*vals)
class Engine:
    def __init__(self,path=None):
        self.lib=C.CDLL(path or os.environ['CINESTART_LIB'])
        self.lib.vmar_cin_topology_flat.argtypes=[I,PI,PI,PI,PI,PI,I,PI]
        self.lib.vmar_cin_topology_flat.restype=I
        self.lib.vmar_cin_twist_bridge.argtypes=[PI,PD,PD,PD,PI]
        self.lib.vmar_cin_twist_bridge.restype=None
    def topology(self,frames,parents,kinds):
        f,p,k=map(_ints,(frames,parents,kinds)); n=len(f)
        if n!=len(p) or n!=len(k) or not 1<=n<=256: raise ValueError('dimensions')
        o=(I*n)(); off=(I*n)(); m=(I*3)()
        s=self.lib.vmar_cin_topology_flat(n,f,p,k,o,off,n,m)
        if s: raise ValueError(f'native status {s}')
        return dict(order=list(o),offset=list(off),root=m[0],nq=m[1],nv=m[2])
    def twist(self,kind,axis,q):
        k=I(_ints([kind])[0]); a=_doubles(axis,3); x=D(q); out=(D*6)(); s=I()
        self.lib.vmar_cin_twist_bridge(C.byref(k),a,C.byref(x),out,C.byref(s))
        if s.value: raise ValueError(f'native status {s.value}')
        return list(out)
    def pose(self,kind,axis,q,home,frames):
        fn=self.lib.vmar_cin_pose_bridge # diagnostic core intentionally has no pose symbol
        fn.argtypes=[PI,PD,PD,PD,PI,PD,PI,PI]; fn.restype=None
        k=I(_ints([kind])[0]); a=_doubles(axis,3); x=D(q); h=_doubles(home,12); f=_ints(frames)
        if len(f)!=2: raise ValueError('expected two frames')
        out=(D*12)(); s=I(); d=I()
        fn(C.byref(k),a,C.byref(x),h,f,out,C.byref(s),C.byref(d))
        if s.value: raise ValueError(f'native status {s.value}; GeoAlgSpa {d.value}')
        return list(out)
    def fk(self,frames,parents,kinds,axes,home,q):
        f,p,k=map(_ints,(frames,parents,kinds)); n=len(f)
        if not 1<=n<=256 or len(p)!=n or len(k)!=n: raise ValueError('dimensions')
        a=_doubles([x for row in axes for x in _doubles(row,3)],3*n)
        h=_doubles([x for row in home for x in _doubles(row,14)],14*n)
        q=list(q); v=_doubles(q,len(q)); out=(D*(14*n))(); bad=I(-1); geo=I()
        fn=self.lib.vmar_cin_fk_flat
        fn.argtypes=[I,PI,PI,PI,PD,I,PD,I,PD,I,PD,I,PI,PI]; fn.restype=I
        s=fn(n,f,p,k,a,len(a),h,len(h),v,len(v),out,len(out),C.byref(bad),C.byref(geo))
        if s: raise ValueError(f'native status {s}; body {bad.value}; GeoAlgSpa {geo.value}')
        return [list(out[14*i:14*i+14]) for i in range(n)]
    def relative(self,a,b):
        fn=self.lib.vmar_cin_relative_bridge; fn.argtypes=[PD,PD,PD,PI,PI]; fn.restype=None
        out=(D*14)(); s=I(); g=I(); fn(_doubles(a,14),_doubles(b,14),out,C.byref(s),C.byref(g))
        if s.value: raise ValueError(f'native status {s.value}; GeoAlgSpa {g.value}')
        return list(out)
    def point(self,pose,p):
        fn=self.lib.vmar_cin_point_bridge; fn.argtypes=[PD,PD,PD,PI,PI]; fn.restype=None
        out=(D*3)(); s=I(); g=I(); fn(_doubles(pose,14),_doubles(p,3),out,C.byref(s),C.byref(g))
        if s.value: raise ValueError(f'native status {s.value}; GeoAlgSpa {g.value}')
        return list(out)
    def _diff(self,op,frames,parents,kinds,axes,home,q,target,p,directions,nd):
        f,par,k=map(_ints,(frames,parents,kinds)); n=len(f)
        if not 1<=n<=256 or len(par)!=n or len(k)!=n: raise ValueError('model dimensions')
        a=_doubles([x for row in axes for x in _doubles(row,3)],3*n)
        h=_doubles([x for row in home for x in _doubles(row,14)],14*n)
        q=list(q); m=len(q)
        if m>=256 or not 0<=nd<=32: raise ValueError('dimensions')
        target=index(target)
        if (op==3 and target!=-1) or (op!=3 and not 0<=target<n): raise ValueError("target index")
        qv=_doubles(q,m); pt=_doubles(p,0 if op==3 else 3)
        dd=_doubles(directions,m*nd); nr,nc=(n,12) if op==3 else (15,m if op==1 else nd)
        out=(D*(nr*nc))(); bad=I(-1); geo=I()
        fn=self.lib.vmar_cin_diff_flat
        fn.argtypes=[I,I,PI,PI,PI,PD,I,PD,I,PD,I,I,PD,I,PD,I,I,PD,I,PI,PI]; fn.restype=I
        s=fn(op,n,f,par,k,a,len(a),h,len(h),qv,m,index(target),pt,len(pt),dd,len(dd),nd,out,len(out),C.byref(bad),C.byref(geo))
        if s: raise ValueError(f'native status {s}; body {bad.value}; GeoAlgSpa {geo.value}')
        return [list(out[i*nc:(i+1)*nc]) for i in range(nr)]
    def jacobians(self,frames,parents,kinds,axes,home,q,target,p):
        """15 x nq: point(3), body(6), spatial(6); rows in angular-linear order for twists."""
        return self._diff(1,frames,parents,kinds,axes,home,q,target,p,[],0)
    def tangents(self,frames,parents,kinds,axes,home,q,target,p,directions,nd):
        """Directions nq x nd; nd explicit (also for nq=0). Result 15 x nd."""
        q=list(q); nd=index(nd); d=list(directions)
        if not 1<=nd<=32 or len(d)!=len(q): raise ValueError('direction dimensions')
        return self._diff(2,frames,parents,kinds,axes,home,q,target,p,[x for row in d for x in _doubles(row,nd)],nd)
    def velocities(self,frames,parents,kinds,axes,home,q,v):
        """n x 12: body(6), spatial(6) per body, fixed base."""
        return self._diff(3,frames,parents,kinds,axes,home,q,-1,[],v,1)

from .prepared import PreparedModel

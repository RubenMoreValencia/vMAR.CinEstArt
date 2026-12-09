#!/usr/bin/env python3
"""Independent analytic homogeneous-matrix derivatives; Python stdlib only.
Native parity requires installed C23. --reference-only is not native PASS.
"""
import argparse,csv,math,random
from oracle_fk import cases,mat,mm,inv,delta,packed,I,Engine
from vmar_cinestart.second_order import motion2,point_acceleration

def add(*ms):return [[sum(m[i][j] for m in ms) for j in range(4)] for i in range(4)]
def scale(s,m):return [[s*x for x in r] for r in m]
def zeros():return [[0.]*4 for _ in range(4)]
def hat(s):
    x,y,z,u,v,w=s;return [[0,-z,y,u],[z,0,-x,v],[-y,x,0,w],[0,0,0,0]]
def vee(m):return [m[2][1],m[0][2],m[1][0],m[0][3],m[1][3],m[2][3]]
def ref(par,k,axis,home,q,v,a):
    off={i:j for j,i in enumerate(i for i,t in enumerate(k) if t)};T={};D={};DD={}
    def visit(i):
        if i in T:return
        H=mat(home[i]);j=par[i]
        if j<0:T[i]=H;D[i]=zeros();DD[i]=zeros();return
        visit(j);ix=off.get(i);x=q[ix] if ix is not None else 0.;vv=v[ix] if ix is not None else 0.;aa=a[ix] if ix is not None else 0.
        S=hat(axis[i]+[0.]*3 if k[i]==1 else [0.]*3+axis[i] if k[i]==2 else [0.]*6)
        L=mm(H,delta(k[i],axis[i],x));Ld=scale(vv,mm(L,S));Ldd=add(scale(aa,mm(L,S)),scale(vv*vv,mm(mm(L,S),S)))
        T[i]=mm(T[j],L);D[i]=add(mm(D[j],L),mm(T[j],Ld));DD[i]=add(mm(DD[j],L),scale(2,mm(D[j],Ld)),mm(T[j],Ldd))
    for i in range(len(par)):visit(i)
    V=[];A=[]
    for i in range(len(par)):
        b=mm(inv(T[i]),D[i]);V.append(vee(b));A.append(vee(add(mm(inv(T[i]),DD[i]),scale(-1,mm(b,b)))))
    return T,D,DD,V,A

def point(M,p):return [sum(M[i][j]*p[j] for j in range(3))+M[i][3] for i in range(3)]
def main():
    ap=argparse.ArgumentParser();ap.add_argument('--lib');ap.add_argument('--out',required=True);ap.add_argument('--reference-only',action='store_true');args=ap.parse_args()
    if not args.reference_only and not args.lib:ap.error('--lib required')
    engine=None if args.reference_only else Engine(args.lib);rows=[]
    def check(case,metric,idx,x,y,tol=2e-10):
        for j,(u,w) in enumerate(zip(x,y)):
            e=abs(u-w);limit=tol*max(1.,abs(w));rows.append((case,metric,idx,j,u,w,e,limit,int(math.isfinite(e) and e<=limit)))
        assert len(x)==len(y)
    fixtures=[('2R_extended',[1,2,3],[-1,0,1],[0,1,1],[[0,0,0],[0,0,1],[0,0,1]],[I+[0,0,0,1,1],I+[0,0,0,1,2],I+[1.5,0,0,2,3]],[0.,0.])]
    fixtures.extend(c for c in cases() if not c[0].startswith('2R/'))
    rng=random.Random(20261209)
    for name,f,par,k,ax,h,q in fixtures:
        v=[1.,2.] if name=='2R_extended' else [rng.uniform(-.5,.5) for _ in q];a=[.4,-.7] if name=='2R_extended' else [rng.uniform(-.5,.5) for _ in q]
        T,D,DD,V,A=ref(par,k,ax,h,q,v,a);_,_,Z,_,B=ref(par,k,ax,h,q,v,[0.]*len(q));world=h[par.index(-1)][12]
        if name=='2R_extended':check(name,'analytic',2,point(DD[2],[1,0,0]),[-10.5,.3,0])
        if engine is None:
            # Reference identities and independent central FD at a bounded step.
            eps=1e-4;Tp,_,_,_,_=ref(par,k,ax,h,[x+eps*y+.5*eps**2*z for x,y,z in zip(q,v,a)],v,a);Tm,_,_,_,_=ref(par,k,ax,h,[x-eps*y+.5*eps**2*z for x,y,z in zip(q,v,a)],v,a)
            for i in range(len(f)):
                check(name,'reference_FD',i,point(DD[i],[.2,-.4,.7]),[(u-2*w+x)/eps**2 for u,w,x in zip(point(Tp[i],[.2,-.4,.7]),point(T[i],[.2,-.4,.7]),point(Tm[i],[.2,-.4,.7]))],3e-5)
            continue
        r=motion2(engine,f,par,k,ax,h,q,v,a);r0=motion2(engine,f,par,k,ax,h,q,v,[0.]*len(q));vel=engine.velocities(f,par,k,ax,h,q,v)
        for i in range(len(f)):
            p=[1.,0.,0.] if name=='2R_extended' else [.2,-.4,.7]
            check(name,'pose',i,r['pose'][i],packed(T[i],world,f[i]));check(name,'velocity',i,r['velocity'][i],V[i]);check(name,'acceleration',i,r['acceleration'][i],A[i]);check(name,'bias',i,r['bias'][i],B[i]);check(name,'bias_identity',i,r['bias'][i],r0['acceleration'][i]);check(name,'velocity_C',i,r['velocity'][i],vel[i][:6])
            pa=point_acceleration(engine,r['pose'][i],r['velocity'][i],r['acceleration'][i],p);pb=point_acceleration(engine,r['pose'][i],r['velocity'][i],r['bias'][i],p)
            check(name,'point_velocity',i,pa['velocity'],point(D[i],p));check(name,'point_acceleration',i,pa['acceleration'],point(DD[i],p));check(name,'point_bias',i,pb['acceleration'],point(Z[i],p))
            # Dense J only at selected targets, not a dependency of recurrence.
            if i in {0,len(f)-1,par.index(-1)}:
                J=engine.jacobians(f,par,k,ax,h,q,i,p);check(name,'A_minus_bias',i,[x-y for x,y in zip(r['acceleration'][i],r['bias'][i])],[sum(x*y for x,y in zip(row,a)) for row in J[3:9]])
    with open(args.out,'w',newline='') as f: w=csv.writer(f);w.writerow(['case','metric','body','component','actual','reference','abs_error','tolerance','pass']);w.writerows(rows)
    print(f"EXT-A {'REFERENCE ONLY' if engine is None else 'native C23 parity'}: {sum(r[-1] for r in rows)}/{len(rows)} PASS; {len(fixtures)} models; max_abs_error={max(r[-3] for r in rows):.8g}")
    assert all(r[-1] for r in rows)
if __name__=='__main__':main()

"""C independent oracle: analytical screw axes and central FD of homogeneous reference.
Reference-only is NOT native parity. No GeoAlgSpa or NumAlg in the reference.
"""
import argparse,csv,math,random,sys
from oracle_fk import cases,ref_model,act,mm,inv,Engine

def cross(a,b):return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]
def rot(m,v):return [sum(m[i][j]*v[j] for j in range(3)) for i in range(3)]
def rt(m,v):return [sum(m[j][i]*v[j] for j in range(3)) for i in range(3)]
def add(a,b):return [x+y for x,y in zip(a,b)]
def sub(a,b):return [x-y for x,y in zip(a,b)]
def pos(m):return [m[i][3] for i in range(3)]
def jac_ref(p,k,a,ref,target,point):
    off={i:j for j,i in enumerate(i for i,x in enumerate(k) if x)};m=len(off)
    J=[[0.]*m for _ in range(15)];i=target;T=ref[target];y=act(T,point);t=pos(T)
    while i>=0:
        if k[i]:
            ax=rot(ref[i],a[i]);o=pos(ref[i]);omega=ax if k[i]==1 else [0.]*3
            lin=cross(o,omega) if k[i]==1 else ax
            pd=add(lin,cross(omega,y));vb=rt(T,add(lin,cross(omega,t)));wb=rt(T,omega)
            for r,x in enumerate(pd+wb+vb+omega+lin):J[r][off[i]]=x
        i=p[i]
    return J

def dot_rows(J,v):return [sum(x*y for x,y in zip(row,v)) for row in J]
def mv_multi(J,D,nd):return [[sum(x*D[i][k] for i,x in enumerate(row)) for k in range(nd)] for row in J]
def fd_twist(T,Tp,Tm,p,h):
    dT=[[(Tp[i][j]-Tm[i][j])/(2*h) for j in range(4)] for i in range(4)]
    # body = T^-1 dT; spatial = dT T^-1; vee uses skew part.
    B=mm(inv(T),dT);S=mm(dT,inv(T))
    def vee(A):return [(A[2][1]-A[1][2])/2,(A[0][2]-A[2][0])/2,(A[1][0]-A[0][1])/2]+[A[i][3] for i in range(3)]
    yd=[(x-y)/(2*h) for x,y in zip(act(Tp,p),act(Tm,p))]
    return yd+vee(B)+vee(S)
def depths(p):
    result=[]
    for i in range(len(p)):
        n=0
        while p[i]>=0:n+=1;i=p[i]
        result.append(n)
    return result

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--lib');ap.add_argument('--out',required=True);ap.add_argument('--reference-only',action='store_true');args=ap.parse_args()
    if not args.reference_only and not args.lib:ap.error('--lib required')
    E=None if args.reference_only else Engine(args.lib);rows=[];rng=random.Random(440)
    def row(case,op,idx,x,y,tol=3e-9):
        err=abs(x-y);rows.append((case,op,idx,x,y,err,tol,int(math.isfinite(err) and err<=tol)))
    for name,f,p,k,a,h,q in cases():
        ref=ref_model(f,p,k,a,h,q);m=len(q);n=len(f);pt=[.2,-.4,.7]
        # Two or more independent perturbations; 32 directions in the largest chain.
        nd=32 if name=='chain/256' else 3
        D=[[rng.uniform(-.2,.2) for _ in range(nd)] for _ in q];v=[d[0] for d in D]
        eps=2e-6;plus=ref_model(f,p,k,a,h,[x+eps*y for x,y in zip(q,v)]);minus=ref_model(f,p,k,a,h,[x-eps*y for x,y in zip(q,v)])
        V=E.velocities(f,p,k,a,h,q,v) if E else None
        targets=sorted({0,n-1,p.index(-1),max(range(n),key=depths(p).__getitem__)})
        for i in range(n):
            J=jac_ref(p,k,a,ref,i,pt);expected=dot_rows(J,v);fd=fd_twist(ref[i],plus[i],minus[i],pt,eps)
            for r,(x,y) in enumerate(zip(expected,fd)):row(name,'reference_FD',f'{i}/{r}',x,y,2e-6)
            if E:
                for r,(x,y) in enumerate(zip(V[i],expected[3:])):row(name,'velocity',f'{i}/{r}',x,y)
            if i not in targets:continue
            expectedD=mv_multi(J,D,nd)
            if E:
                native=E.jacobians(f,p,k,a,h,q,i,pt);nativeD=E.tangents(f,p,k,a,h,q,i,pt,D,nd)
                for r in range(15):
                    for c in range(m):row(name,'jacobian',f'{i}/{r}/{c}',native[r][c],J[r][c],0 if J[r][c]==0 and not any(J[s][c] for s in range(15)) else 3e-9)
                    for c in range(nd):row(name,'tangent',f'{i}/{r}/{c}',nativeD[r][c],expectedD[r][c])
                    row(name,'native_FD',f'{i}/{r}',nativeD[r][0],fd[r],2e-6)
        if name.startswith('2R/'):
            u,w=q[2],q[0]; J=jac_ref(p,k,a,ref,0,[1,0,0]);s=math.sin(u+w);c=math.cos(u+w)
            ex=[[-s,0.,-1.5*math.sin(u)-s],[c,0.,1.5*math.cos(u)+c],[0.,0.,0.]]
            for r in range(3):
                for col in range(3):row(name,'analytic_2R',f'{r}/{col}',J[r][col],ex[r][col],2e-13)
    if E:
        _,f,p,k,a,h,q=next(cases());pt=[1,0,0]
        tests=[lambda:E.jacobians(f,p,k,a,h,q[:-1],0,pt),lambda:E.jacobians(f,p,k,a,h,q,4,pt),lambda:E.jacobians(f,p,k,a,h,q,0,[float('nan'),0,0]),lambda:E.tangents(f,p,k,a,h,q,0,pt,[[0.],[float('nan')],[0.]],1),lambda:E.velocities(f,p,k,a,h,q,[0.,float('nan'),0.])]
        for i,fun in enumerate(tests):
            try:fun();x=0
            except ValueError:x=1
            row('reject','contract',i,x,1,0)
    with open(args.out,'w',newline='') as file:
        wr=csv.writer(file);wr.writerow(['case','op','component','actual','reference','abs_error','atol','pass']);wr.writerows(rows)
    from collections import Counter
    print('Python MP-F4-C '+('REFERENCE ONLY' if E is None else 'RUNTIME C23')+f': {sum(r[-1] for r in rows)}/{len(rows)} PASS; max_abs_error={max(r[5] for r in rows):.6g}')
    print(dict(Counter(r[1] for r in rows)))
    return 0 if all(r[-1] for r in rows) else 1
if __name__=='__main__':sys.exit(main())

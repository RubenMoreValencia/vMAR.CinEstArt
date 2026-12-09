"""Independent homogeneous-matrix reference; no Geo/NumAlg in the reference.
--reference-only checks reference invariants, never claims native parity.
"""
import argparse,csv,math,random,sys,time
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
I=[1.,0,0,0,1,0,0,0,1]
def mat(p): return [p[0:3]+[p[9]],p[3:6]+[p[10]],p[6:9]+[p[11]],[0.,0,0,1]]
def mm(a,b):return [[sum(a[i][k]*b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]
def packed(m,to,fr):return [m[i][j] for i in range(3) for j in range(3)]+[m[i][3] for i in range(3)]+[to,fr]
def inv(m):
    r=[[m[j][i] for j in range(3)] for i in range(3)]
    return [r[i]+[-sum(r[i][j]*m[j][3] for j in range(3))] for i in range(3)]+[[0.,0,0,1]]
def act(m,p):return [sum(m[i][j]*p[j] for j in range(3))+m[i][3] for i in range(3)]
def delta(kind,a,q):
    if kind==1:
        x,y,z=a;c=math.cos(q);s=math.sin(q);u=1-c
        R=[c+x*x*u,x*y*u-z*s,x*z*u+y*s,y*x*u+z*s,c+y*y*u,y*z*u-x*s,z*x*u-y*s,z*y*u+x*s,c+z*z*u];t=[0.,0,0]
    else:R=I;t=[q*x for x in a] if kind==2 else [0.,0,0]
    return mat(R+t)
def ref_model(f,p,k,a,h,q):
    coord={i:x for i,x in zip((i for i in range(len(f)) if k[i]),q)}; cache={}
    def visit(i):
        if i not in cache:
            H=mat(h[i]);cache[i]=H if p[i]<0 else mm(visit(p[i]),mm(H,delta(k[i],a[i],coord.get(i,0.))))
        return cache[i]
    return [visit(i) for i in range(len(f))]
def cases():
    # Analytic 2R, branching prismatic; q order in shuffled input.
    f=[30,40,20,10];p=[2,3,3,-1];k=[1,2,1,0];a=[[0,0,1],[1,0,0],[0,0,1],[0,0,0]];h=[I+[1.5,0,0,20,30],I+[0,2,0,10,40],I+[0,0,0,10,20],I+[0,0,0,10,10]]
    for u in range(-5,6):
        for v in range(-5,6):yield f'2R/{u}/{v}',f,p,k,a,h,[v*.25,.25,u*.25]
    rng=random.Random(430)
    for n in (1,2,3,16,17,32,64,128,256):
        for chain in (True,False):
            parents=[-1]+[i-1 if chain else rng.randrange(i) for i in range(1,n)]; kinds=[0]+[rng.randrange(3) for _ in range(1,n)]
            axes=[];home=[];vals=[]
            for i in range(n):
                a0=[rng.uniform(-1,1) for _ in range(3)] if kinds[i] else [0.,0,0]; norm=math.sqrt(sum(x*x for x in a0));axes.append([x/norm for x in a0] if norm else a0)
                # Rotated home about x; external base with nontrivial orientation.
                c,s=math.cos(.13*(i+1)),math.sin(.13*(i+1));r=[1,0,0,0,c,-s,0,s,c];home.append(r+[.02,-.03,.01,999 if i==0 else parents[i]+1,i+1]);vals.append(rng.uniform(-.7,.7))
            perm=list(range(n));rng.shuffle(perm);ix={v:i for i,v in enumerate(perm)}
            yield f'{"chain" if chain else "tree"}/{n}',[i+1 for i in perm],[-1 if parents[i]<0 else ix[parents[i]] for i in perm],[kinds[i] for i in perm],[axes[i] for i in perm],[home[i] for i in perm],[vals[i] for i in perm if kinds[i]]
def main():
    parser=argparse.ArgumentParser();parser.add_argument('--lib');parser.add_argument('--out',required=True);parser.add_argument('--reference-only',action='store_true');args=parser.parse_args()
    if not args.reference_only and not args.lib:parser.error('--lib required for native comparison')
    engine=None if args.reference_only else Engine(args.lib);rows=[];max_tol=3e-10
    def row(case,op,idx,x,y,tol=max_tol):
        err=abs(x-y);rows.append((case,op,idx,x,y,err,tol,int(math.isfinite(err) and err<=tol)))
    for name,f,p,k,a,h,q in cases():
        ref=ref_model(f,p,k,a,h,q);world=h[p.index(-1)][12]
        if name.startswith('2R/'):
            expected=[1.5*math.cos(q[2])+math.cos(q[2]+q[0]),1.5*math.sin(q[2])+math.sin(q[2]+q[0]),0.]
            for j,(x,y) in enumerate(zip(act(ref[0],[1,0,0]),expected)):row(name,'reference_analytic',j,x,y,2e-13)
        if engine is None:
            for i,m in enumerate(ref):
                prod=mm(inv(m),m)
                for j in range(4):
                    for z in range(4):row(name,'reference_inverse',f'{i}/{j}/{z}',prod[j][z],float(j==z))
            continue
        actual=engine.fk(f,p,k,a,h,q)
        for i,m in enumerate(ref):
            expected=packed(m,world,f[i]);
            for j,(x,y) in enumerate(zip(actual[i],expected)):row(name,'fk',f'{i}/{j}',x,y,0 if j>=12 else max_tol)
            for j,(x,y) in enumerate(zip(engine.point(actual[i],[.2,-.4,.7]),act(m,[.2,-.4,.7]))):row(name,'point',f'{i}/{j}',x,y)
        # Relative across branches, not only along an edge.
        for i,j in [(0,len(f)-1),(len(f)-1,0)]:
            expected=packed(mm(inv(ref[i]),ref[j]),f[i],f[j]);
            for z,(x,y) in enumerate(zip(engine.relative(actual[i],actual[j]),expected)):row(name,'relative',f'{i}/{j}/{z}',x,y,0 if z>=12 else max_tol)
    if engine:
        _,f,p,k,a,h,q=next(cases());bad=[(f,p,k,a,h,q[:-1]),(f,[2,3,0,-1],k,a,h,q),(f,p,k,a,[h[0][0:12]+[999,30]]+h[1:],q),(f,p,k,a,h,[float('nan')]+q[1:])]
        for i,data in enumerate(bad):
            try:engine.fk(*data);v=0
            except ValueError:v=1
            row('reject','contract',i,v,1,0)
    with open(args.out,'w',newline='') as file:
        w=csv.writer(file);w.writerow(['case','op','component','actual','reference','abs_error','atol','pass']);w.writerows(rows)
    mode='REFERENCE ONLY (no native parity)' if not engine else 'RUNTIME C23 parity'
    print(f'Python MP-F4-B {mode}: {sum(r[-1] for r in rows)}/{len(rows)} PASS; max_abs_error={max(r[5] for r in rows):.3g}')
    return 0 if all(r[-1] for r in rows) else 1
if __name__=='__main__':sys.exit(main())

import argparse,csv,math,random,time,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);p.add_argument('--full',action='store_true');args=p.parse_args()
e=Engine(args.lib); rng=random.Random(421); rows=[]
def record(case,actual,expected,tol,t0):
    error=abs(actual-expected); rows.append((case,421,actual,expected,error,tol,int(error<=tol),time.perf_counter()-t0))
for j in range(120):
    a=[rng.uniform(-1,1) for _ in range(3)]; n=math.sqrt(sum(x*x for x in a)); a=[x/n for x in a]; q=rng.uniform(-3,3)
    for k in [1,2]:
        t0=time.perf_counter(); actual=e.twist(k,a,q); ref=[q*x for x in a]+[0.]*3 if k==1 else [0.]*3+[q*x for x in a]
        for i,(x,y) in enumerate(zip(actual,ref)): record(f'twist/{j}/{k}/{i}',x,y,2e-14,t0)
for n in [1,2,3,16,17,64,256]:
    parents=[-1]+[rng.randrange(i) for i in range(1,n)]; kinds=[0]+[rng.randrange(3) for _ in range(1,n)]; perm=list(range(n));rng.shuffle(perm); inv={old:new for new,old in enumerate(perm)}
    pp=[-1 if parents[i]<0 else inv[parents[i]] for i in perm]; kk=[kinds[i] for i in perm];t0=time.perf_counter();r=e.topology([i+1 for i in perm],pp,kk); pos={i:j for j,i in enumerate(r['order'])}
    record(f'topology/{n}/root',r['root'],inv[0],0,t0);record(f'topology/{n}/nq',r['nq'],sum(x!=0 for x in kk),0,t0);record(f'topology/{n}/nv',r['nv'],r['nq'],0,t0)
    record(f'topology/{n}/permutation',int(sorted(r['order'])==list(range(n))),1,0,t0)
    for i,j in enumerate(pp):
        if j>=0: record(f'topology/{n}/edge/{i}',int(pos[j]<pos[i]),1,0,t0)
        record(f'topology/{n}/offset/{i}',r['offset'][i],sum(x!=0 for x in kk[:i]) if kk[i] else -1,0,t0)
for i,(f,p,k) in enumerate([([1,2],[1,0],[1,1]),([1,2,3],[-1,2,1],[0,1,1]),([1,1],[-1,0],[0,1]),([1,2],[-1,4],[0,1]),([1,2],[-1,-1],[0,0])]):
    t0=time.perf_counter()
    try: e.topology(f,p,k); rejected=0
    except ValueError: rejected=1
    record(f'reject/{i}',rejected,1,0,t0)
if args.full:
    h=[0,-1,0,1,0,0,0,0,1,1,2,3]
    for j in range(61):
        q=(j-30)/10;c=math.cos(q);s=math.sin(q)
        for k,ref in [(1,[0,-c,s,1,0,0,0,s,c,1,2,3]),(2,h[:9]+[1,2+q,3])]:
            t0=time.perf_counter();actual=e.pose(k,[1,0,0],q,h,[1,2])
            for i,(x,y) in enumerate(zip(actual,ref)):record(f'pose/{j}/{k}/{i}',x,y,1e-12,t0)
with open(args.out,'w',newline='') as f:
    w=csv.writer(f);w.writerow(['case','seed','actual','reference','abs_error','atol','pass','elapsed_s']);w.writerows(rows)
print(f"Python independent oracle: {sum(r[6] for r in rows)}/{len(rows)} PASS; full={args.full}")
if not all(r[6] for r in rows):sys.exit(1)

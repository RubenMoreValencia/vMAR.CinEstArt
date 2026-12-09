#!/usr/bin/env python3
"""Paired study, same initial condition/goal per policy. Records all outcomes and accepted steps."""
import argparse,csv,ctypes as C,math
from pathlib import Path
from oracle_inverse import isolated,xy,ID,F,P,K,AX,H,Engine,ik,config

def main():
    p=argparse.ArgumentParser();p.add_argument('--lib',required=True);p.add_argument('--out',required=True);p.add_argument('--full',action='store_true');a=p.parse_args();lib=C.CDLL(a.lib);eng=Engine(a.lib) if a.full else None
    summary=[];trace=[]
    for label,q0,goal in [('regular',[.2,.6],[1.4,1.1]),('near',[0,.001],[2,0]),('singular',[0,0],[2,0]),('outside',[0,0],[3,0]),('multiple_positive',[0,.9],[1.7,0]),('multiple_negative',[0,-.9],[1.7,0])]:
        for st in range(3):
            for esc in (0,.3):
                cfg=config(2,strategy=st,near=.05,lambda_min=.001,lambda_max=.1,escape_step=esc);lo=[-6.3]*2;hi=[6.3]*2;post=[0,0];qs=[1,1]
                r=ik(eng,F,P,K,AX,H,2,3,[1,0,0],goal+[0],ID,q0,lo,hi,[1,1],qs,post,cfg) if eng else isolated(lib,goal,q0,lo,hi,qs,post,cfg)
                rid=f'{label}/{st}/{esc}';err=math.hypot(*(g-y for g,y in zip(goal,xy(r['q']))));summary.append(dict(case=rid,scenario=label,strategy=st,escape=esc,termination=r['reason'],initial_norm=r['initial_norm'],final_norm=err,iterations=int(r['iterations']),evaluations=int(r['evaluations']),escapes=int(r['escapes']),path_length=r['path_length'],q1=r['q'][0],q2=r['q'][1],rank=r['rank'],classification=r['classification'],lambda_final=r['lambda_final']))
                trace.extend(dict(case=rid,**row) for row in r['trace'])
    path=Path(a.out);path.parent.mkdir(parents=True,exist_ok=True)
    for file,rows in [(path,summary),(path.with_name(path.stem+'_trace.csv'),trace)]:
        with file.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=rows[0].keys());w.writeheader();w.writerows(rows)
    print(f'E study: {len(summary)} cases, {len(trace)} accepted-state records; full={a.full}')
if __name__=='__main__':main()

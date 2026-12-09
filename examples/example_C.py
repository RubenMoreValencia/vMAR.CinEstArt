"""Run from project root after native gate; accepts installed library path."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'bindings/python'))
from vmar_cinestart import Engine
E=Engine(sys.argv[1]);I=[1,0,0,0,1,0,0,0,1]
f=[10,20,30];pa=[-1,0,1];k=[0,1,1];a=[[0,0,0],[0,0,1],[0,0,1]]
h=[I+[0,0,0,10,10],I+[0,0,0,10,20],I+[1.5,0,0,20,30]];q=[.4,.65];v=[.5,-.3];p=[1.,0,0]
model=(f,pa,k,a,h,q);J=E.jacobians(*model,2,p);d=E.tangents(*model,2,p,[[v[0],1],[v[1],0]],2);V=E.velocities(*model,v)
print('Jp:',J[:3]);print('Jb:',J[3:9]);print('Js:',J[9:]);print('Point velocity:',[r[0] for r in d[:3]]);print('All-body velocities:',V)

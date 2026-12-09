"""Run using the installed 1.1.0 library (CINESTART_LIB). Standard Python only."""
from vmar_cinestart import Engine
from vmar_cinestart.second_order import motion2, point_acceleration
I=[1,0,0,0,1,0,0,0,1]
e=Engine()
r=motion2(e,[1,2,3],[-1,0,1],[0,1,1],[[0,0,0],[0,0,1],[0,0,1]],
          [I+[0,0,0,1,1],I+[0,0,0,1,2],I+[1.5,0,0,2,3]], [0,0],[1,2],[0,0])
p=point_acceleration(e,r['pose'][2],r['velocity'][2],r['acceleration'][2],[1,0,0])
print(p)
assert abs(p['acceleration'][0]+10.5)<1e-9

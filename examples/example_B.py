from vmar_cinestart import Engine
from math import cos, sin
engine=Engine() # CINESTART_LIB: installed native library
I=[1,0,0,0,1,0,0,0,1]
poses=engine.fk([1,2,3],[-1,0,1],[0,1,1],[[0,0,0],[0,0,1],[0,0,1]],
    [I+[0,0,0,1,1],I+[0,0,0,1,2],I+[1.5,0,0,2,3]],[.4,.5])
y=engine.point(poses[2],[1,0,0]);print(y)
print('Analytic:',1.5*cos(.4)+cos(.9),1.5*sin(.4)+sin(.9),0)

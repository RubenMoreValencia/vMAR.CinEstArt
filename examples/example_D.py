import os,math
from vmar_cinestart import Engine
from vmar_cinestart.diagnostic import diagnostic
engine=Engine(os.environ['CINESTART_LIB'])
q=.001
J=[[-math.sin(q),-math.sin(q)],[1.5+math.cos(q),math.cos(q)]]
d=diagnostic(engine,J,[1,1],[1,1],2,[1,0],[1,0],lam=.03)
print({k:d[k] for k in ('rank','classification','sigma','task_condition','pinv','damped','task_action','null_action')})

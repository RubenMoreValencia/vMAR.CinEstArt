from vmar_cinestart import Engine
# Set CINESTART_LIB to the installed native library before running.
e=Engine(); print(e.topology([1,2,3],[-1,0,1],[0,1,2])); print(e.twist(1,[0,0,1],0.5))

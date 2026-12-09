import os
import pytest
from vmar_cinestart import Engine
from vmar_cinestart.second_order import motion2,point_acceleration

def test_second_order_native():
    e=Engine(os.environ['CINESTART_LIB']);I=[1,0,0,0,1,0,0,0,1]
    model=([1,2,3],[-1,0,1],[0,1,1],[[0,0,0],[0,0,1],[0,0,1]],[I+[0,0,0,1,1],I+[0,0,0,1,2],I+[1.5,0,0,2,3]])
    r=motion2(e,*model,[0,0],[1,2],[.4,-.7]);p=point_acceleration(e,r['pose'][2],r['velocity'][2],r['acceleration'][2],[1,0,0])
    assert p['velocity']==pytest.approx([0,4.5,0],abs=1e-10)
    assert p['acceleration']==pytest.approx([-10.5,.3,0],abs=1e-10)
    z=motion2(e,*model,[0,0],[1,2],[0,0]);assert r['bias'][2]==pytest.approx(z['acceleration'][2],abs=1e-10)
    with pytest.raises(ValueError):motion2(e,*model,[0,0],[1,float('nan')],[0,0])

import os
import pytest
from vmar_cinestart import Engine, PreparedModel
from vmar_cinestart.second_order import motion2, point_acceleration

def test_prepared_motion_and_simultaneous_tasks_match_scalar_calls():
    e=Engine(os.environ['CINESTART_LIB']); I=[1,0,0,0,1,0,0,0,1]
    model=([1,2,3],[-1,0,1],[0,1,1],[[0,0,0],[0,0,1],[0,0,1]],
           [I+[0,0,0,1,1],I+[0,0,0,1,2],I+[1.5,0,0,2,3]])
    q,v,a=[0,0],[1,2],[.4,-.7]
    reference=motion2(e,*model,q,v,a)
    with PreparedModel(e,*model) as prepared:
        actual=prepared.motion2(q,v,a)
        for field in ('pose','velocity','acceleration','bias'):
            assert len(actual[field])==len(reference[field])
            for got,want in zip(actual[field],reference[field]):
                if field=='pose':
                    assert got[:12]==pytest.approx(want[:12],abs=1e-11)
                    assert got[12:]==want[12:]
                else:
                    assert got==pytest.approx(want,abs=1e-11)
        tasks=[(2,[1,0,0]),(2,[0,1,0]),(1,[.25,0,0])]
        batch=prepared.tasks2(q,v,a,tasks)
        for row,(body,point) in zip(batch,tasks):
            scalar=point_acceleration(e,reference['pose'][body],reference['velocity'][body],
                                      reference['acceleration'][body],point)
            bias=point_acceleration(e,reference['pose'][body],reference['velocity'][body],
                                    reference['bias'][body],point)
            assert row['velocity']==pytest.approx(scalar['velocity'],abs=1e-11)
            assert row['acceleration']==pytest.approx(scalar['acceleration'],abs=1e-11)
            assert row['bias']==pytest.approx(bias['acceleration'],abs=1e-11)
    with pytest.raises(RuntimeError):
        prepared.motion2(q,v,a)

def test_prepared_zero_coordinate_model_and_invalid_task():
    e=Engine(os.environ['CINESTART_LIB']); I=[1,0,0,0,1,0,0,0,1]
    model=([1],[-1],[0],[[0,0,0]],[I+[0,0,0,1,1]])
    with PreparedModel(e,*model) as prepared:
        result=prepared.motion2([],[],[])
        assert len(result['pose'])==1
        with pytest.raises(ValueError): prepared.tasks2([],[],[],[(2,[0,0,0])])

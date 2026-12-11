import os, math
from importlib.metadata import version
import pytest
from vmar_cinestart import Engine
from vmar_cinestart.diagnostic import diagnostic
from vmar_cinestart.inverse import config, ik
from vmar_cinestart.trace import interpret_trace

@pytest.fixture
def engine():
    return Engine(os.environ["CINESTART_LIB"])

def test_version_and_core(engine):
    assert version("vmar-cinestart")=="1.2.0"
    assert engine.topology([1,2],[-1,0],[0,1])["nq"]==1
    assert engine.twist(1,[0,0,1],.5)==pytest.approx([0,0,.5,0,0,0])
    with pytest.raises(ValueError):engine.twist(1,[0,0,2],.5)

def test_spectrum(engine):
    d=diagnostic(engine,[[3,0],[0,2]],[1,1],[1,1],2,[0,0],[1,0])
    assert d["rank"]==2
    assert d["sigma"]==pytest.approx([3,2])
    assert d["task_condition"]==pytest.approx(1.5)

def test_trace_semantics():
    t=interpret_trace({"trace":[dict(iteration=0,norm=.5,step=0,rank=0,classification=0,**{"lambda":0},kind=0,evaluations=1),dict(iteration=1,norm=.2,step=.3,rank=1,classification=2,**{"lambda":.1},kind=3,evaluations=2)]})
    assert t[0]["rank_before"] is None
    assert t[1]["rank_before"]==1 and t[1]["residual_after"]==.2

@pytest.mark.skipif(os.getenv("CIN_TEST_ISOLATED")=="1",reason="explicit isolated core+D run; not full IK")
def test_full_articulated(engine):
    I=[1,0,0,0,1,0,0,0,1];f=[1,2,3];par=[-1,0,1];k=[0,1,1];a=[[0,0,0],[0,0,1],[0,0,1]]
    h=[I+[0,0,0,1,1],I+[0,0,0,1,2],I+[1.5,0,0,2,3]];q=[.2,.5];p=[1,0,0]
    xy=[1.5*math.cos(.2)+math.cos(.7),1.5*math.sin(.2)+math.sin(.7),0]
    assert engine.point(engine.fk(f,par,k,a,h,q)[2],p)==pytest.approx(xy)
    J=engine.jacobians(f,par,k,a,h,q,2,p)
    assert J[0]==pytest.approx([-xy[1],-math.sin(.7)])
    res=ik(engine,f,par,k,a,h,2,3,p,[2,0,0],I,[0,0],[-3,-3],[3,3],[1,1],[1,1],[0,0],config(2))
    assert res["reason"]=="reached" and res["final_norm"]<1e-9 and res["escapes"]>0
    tr=interpret_trace(res);assert all(a["residual_after"]>b["residual_after"] for a,b in zip(tr,tr[1:]))

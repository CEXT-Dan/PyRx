from __future__ import annotations

from pyrx import Br


class TestElement2dNodeTraverser:
    # set/get Element/Node, getSurfaceNormal, getParamPoint deferred:
    # Phase 0 probe found no mesh data in TestBrep.dwg (15x AcDb3dSolid only).
    def test_Element2dNodeTraverserDefaultConstructor(self):
        assert isinstance(Br.Element2dNodeTraverser(), Br.Element2dNodeTraverser)

    def test_Element2dNodeTraverserStatic(self):
        assert Br.Element2dNodeTraverser.className() == "AcBrElement2dNodeTraverser"
        assert Br.Element2dNodeTraverser.desc() is not None

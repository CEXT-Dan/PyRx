from __future__ import annotations

from pyrx import Br


class TestMesh2dElement2dTraverser:
    # get/set Mesh/Element deferred: Phase 0 probe found no mesh data in
    # TestBrep.dwg (15x AcDb3dSolid only), so no populated mesh is available.
    def test_Mesh2dElement2dTraverserDefaultConstructor(self):
        assert isinstance(Br.Mesh2dElement2dTraverser(), Br.Mesh2dElement2dTraverser)

    def test_Mesh2dElement2dTraverserStatic(self):
        assert Br.Mesh2dElement2dTraverser.className() == "AcBrMesh2dElement2dTraverser"
        assert Br.Mesh2dElement2dTraverser.desc() is not None

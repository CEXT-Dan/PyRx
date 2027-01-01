from __future__ import annotations

from pyrx import Br


class TestMesh2d:
    # generate() + PyBrMesh2dFilter deferred (Phase 0 NO-GO): TestBrep.dwg
    # contains only 15x AcDb3dSolid, no mesh/2D source to populate a filter
    # target, and the filter/control surface would be untested.
    def test_Mesh2dDefaultConstructor(self):
        assert isinstance(Br.Mesh2d(), Br.Mesh2d)
        assert isinstance(Br.Mesh2d(), Br.Mesh)

    def test_Mesh2dStatic(self):
        assert Br.Mesh2d.className() == "AcBrMesh2d"
        assert Br.Mesh2d.desc() is not None

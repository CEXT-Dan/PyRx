from __future__ import annotations

from pyrx import Br


class TestElement2d:
    # getNormal() deferred: Phase 0 probe found no mesh data in TestBrep.dwg
    # (15x AcDb3dSolid only), so no populated element is available.
    def test_Element2dDefaultConstructor(self):
        assert isinstance(Br.Element2d(), Br.Element2d)

    def test_Element2dStatic(self):
        assert Br.Element2d.className() == "AcBrElement2d"
        assert Br.Element2d.desc() is not None

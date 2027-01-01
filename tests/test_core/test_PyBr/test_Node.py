from __future__ import annotations

from pyrx import Br


class TestNode:
    # getPoint() deferred: Phase 0 probe found no mesh data in TestBrep.dwg
    # (15x AcDb3dSolid only), so no populated node is available.
    def test_NodeDefaultConstructor(self):
        assert isinstance(Br.Node(), Br.Node)

    def test_NodeStatic(self):
        assert Br.Node.className() == "AcBrNode"
        assert Br.Node.desc() is not None

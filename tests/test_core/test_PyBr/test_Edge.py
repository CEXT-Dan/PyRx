from __future__ import annotations

import pytest

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestEdge:
    @pytest.mark.known_failure_BRX
    def test_EdgeCube(self, db_brep: Db.Database):
        edges = Br.EdgeTraverser(_brep(db_brep, "195e")).getEdges()
        assert len(edges) == 12
        for edge in edges:
            assert edge.getCurveType() == Ge.EntityId.kLineSeg3d
            assert isinstance(edge.getCurve(), Ge.ExternalCurve3d)
            assert isinstance(edge.getOrientToCurve(), bool)
            assert isinstance(edge.getVertex1().getPoint(), Ge.Point3d)
            assert isinstance(edge.getVertex2().getPoint(), Ge.Point3d)
            assert isinstance(edge.getCurveAsNurb(), Ge.NurbCurve3d)

    def test_EdgeCylinderCurveTypes(self, db_brep: Db.Database):
        edges = Br.EdgeTraverser(_brep(db_brep, "1962")).getEdges()
        types = [edge.getCurveType() for edge in edges]
        assert len(edges) == 2
        assert all(t == Ge.EntityId.kCircArc3d for t in types)

    def test_EdgeStatic(self):
        assert Br.Edge.className() == "AcBrEdge"
        assert Br.Edge.desc() is not None

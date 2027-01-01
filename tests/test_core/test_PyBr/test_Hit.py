from __future__ import annotations

import pytest

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


def _hit(db: Db.Database) -> Br.Hit:
    brep = _brep(db, "195e")
    vertices = Br.VertexTraverser(brep).getVertexs()
    hits = brep.getLineContainment(
        Ge.LineSeg3d(vertices[0].getPoint(), vertices[1].getPoint()), 0
    )
    assert hits
    return hits[0]


class TestHit:
    def test_HitDefaultConstructor(self):
        assert isinstance(Br.Hit(), Br.Hit)

    @pytest.mark.known_failure_BRX
    def test_HitFromLineContainment(self, db_brep: Db.Database):
        hit = _hit(db_brep)
        assert isinstance(hit.getEntityHit(), Br.Entity)
        assert isinstance(hit.getEntityEntered(), Br.Entity)
        assert isinstance(hit.getEntityAssociated(), Br.Entity)
        assert isinstance(hit.getPoint(), Ge.Point3d)
        hit.setValidationLevel(Br.ValidationLevel.kNoValidation)
        assert hit.getValidationLevel() == Br.ValidationLevel.kNoValidation
        assert isinstance(hit.brepChanged(), bool)
        assert isinstance(hit.isEqualTo(Br.Hit()), bool)
        assert hit.isNull() is False

    def test_HitStatic(self):
        assert Br.Hit.className() == "AcBrHit"
        assert Br.Hit.desc() is not None

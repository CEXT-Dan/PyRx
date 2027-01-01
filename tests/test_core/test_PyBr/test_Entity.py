from __future__ import annotations

import pytest

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    obj_id = db.getObjectId(False, Db.Handle(handle))
    return Br.Brep(Db.Entity(obj_id))


class TestEntity:
    def test_EntityVolumeAndSurfaceArea(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")  # 100x100x100 cube
        assert brep.getVolume()[0] == pytest.approx(1_000_000.0, rel=1e-6)
        assert brep.getVolume(1e-6)[0] == pytest.approx(1_000_000.0, rel=1e-6)
        # Regression: getSurfaceArea(tol) previously called getVolume().
        assert brep.getSurfaceArea()[0] == pytest.approx(60_000.0, rel=1e-6)
        assert brep.getSurfaceArea(1e-6)[0] == pytest.approx(60_000.0, rel=1e-6)

    def test_EntityPerimeterLength(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        assert brep.getPerimeterLength()[0] > 0
        assert brep.getPerimeterLength(1e-6)[0] == pytest.approx(
            brep.getPerimeterLength()[0], rel=1e-6
        )

    def test_EntityGetMassPropsArities(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        props0 = brep.getMassProps()[0]
        assert props0.volume() == pytest.approx(1_000_000.0, rel=1e-6)
        # Density-only overload (previously missing).
        props1, tol1 = brep.getMassProps(2.0)
        assert isinstance(tol1, float)
        assert props1.volume() == pytest.approx(1_000_000.0, rel=1e-6)
        assert props1.mass() == pytest.approx(2.0 * props1.volume(), rel=1e-6)
        props2, tol2 = brep.getMassProps(2.0, 1e-6)
        assert isinstance(tol2, float)
        assert props2.mass() == pytest.approx(2.0 * props2.volume(), rel=1e-6)

    def test_EntityContainment(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        vertex = Br.VertexTraverser(brep).getVertexs()[0]
        point = vertex.getPoint()
        container, relation = brep.getPointContainment(point)
        assert isinstance(container, Br.Entity)
        assert relation is not None
        vertices = Br.VertexTraverser(brep).getVertexs()
        hits = brep.getLineContainment(Ge.LineSeg3d(vertices[0].getPoint(), vertices[1].getPoint()), 0)
        assert isinstance(hits, list)
        assert len(hits) >= 1
        assert isinstance(hits[0], Br.Hit)

    @pytest.mark.known_failure_BRX
    def test_EntityBoundBlockBrepAndSubentPath(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        assert brep.getBoundBlock() is not None
        assert isinstance(brep.getBrep(), Br.Brep)
        # Traverser-obtained faces carry no subentity path; set one explicitly.
        face = Br.FaceTraverser(brep).getFace()
        path = Db.FullSubentPath(
            db_brep.getObjectId(False, Db.Handle("195e")), Db.SubentType.kFaceSubentType, 1
        )
        face.setSubentPath(path)
        assert face.getSubentPath() == path

    @pytest.mark.known_failure_BRX
    def test_EntityValidationAndStatic(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        assert brep.isNull() is False
        assert isinstance(brep.brepChanged(), bool)
        assert isinstance(brep.checkEntity(), bool)
        brep.setValidationLevel(Br.ValidationLevel.kNoValidation)
        assert brep.getValidationLevel() == Br.ValidationLevel.kNoValidation
        brep.setValidationLevel(Br.ValidationLevel.kFullValidation)
        assert brep.getValidationLevel() == Br.ValidationLevel.kFullValidation
        assert Br.Entity.className() == "AcBrEntity"
        assert Br.Entity.desc() is not None
        with pytest.raises(Exception):
            Br.Entity()  # noqa: B018 - no_init by design

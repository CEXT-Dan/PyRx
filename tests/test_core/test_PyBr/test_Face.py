from __future__ import annotations

import pytest

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


def _face(db: Db.Database, handle: str) -> Br.Face:
    return Br.FaceTraverser(_brep(db, handle)).getFaces()[0]


class TestFace:
    @pytest.mark.known_failure_BRX
    def test_FaceCube(self, db_brep: Db.Database):
        face = _face(db_brep, "195e")
        assert face.getSurfaceType() == Ge.EntityId.kPlane
        assert isinstance(face.getSurface(), Ge.Surface)
        assert isinstance(face.getOrientToSurface(), bool)
        assert face.getArea() == pytest.approx(10_000.0)
        assert face.getAreaWithTol(1e-6)[0] == pytest.approx(10_000.0)
        assert isinstance(face.getShell(), Br.Shell)  # acad proof; _BRXTARGET270 guard deferred

    @pytest.mark.known_failure_BRX
    def test_FaceCylinder(self, db_brep: Db.Database):
        face = _face(db_brep, "1962")
        assert isinstance(face.getSurface(), Ge.Surface)
        assert face.getArea() > 0
        assert isinstance(face.getAreaWithTol(1e-6)[0], float)

    @pytest.mark.known_failure_BRX
    def test_FaceSurfaceAsNurb(self, db_brep: Db.Database):
        for handle in ("195e", "1962"):
            face = _face(db_brep, handle)
            assert isinstance(face.getSurfaceAsNurb(), Ge.NurbSurface)
            nurbs = face.getSurfaceAsTrimmedNurbs()
            assert isinstance(nurbs, list)
            assert len(nurbs) >= 1
            assert all(isinstance(n, Ge.ExternalBoundedSurface) for n in nurbs)

    def test_FaceStatic(self):
        assert Br.Face.className() == "AcBrFace"
        assert Br.Face.desc() is not None

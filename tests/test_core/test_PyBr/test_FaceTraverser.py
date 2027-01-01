from __future__ import annotations

import pytest

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestFaceTraverser:
    def test_FaceTraverserConstructorsAndLists(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        trav = Br.FaceTraverser()
        trav.setBrep(brep)
        assert isinstance(trav.getBrep(), Br.Brep)
        assert len(trav.getFaces()) == 6
        assert all(face.getArea() == pytest.approx(10_000.0) for face in trav.getFaces())
        assert len(Br.FaceTraverser(brep).getFaces()) == 6
        assert isinstance(Br.FaceTraverser(brep).getFace(), Br.Face)

    def test_FaceTraverserSetBrepAndFaceAndSetFace(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        face = Br.FaceTraverser(brep).getFaces()[0]
        trav = Br.FaceTraverser()
        trav.setBrepAndFace(face)  # regression: must call setBrepAndFace, not setFace
        assert isinstance(trav.getBrep(), Br.Brep)
        assert trav.getFace().getArea() == pytest.approx(10_000.0)
        trav2 = Br.FaceTraverser(brep)
        trav2.setFace(face)
        assert trav2.getFace().getArea() == pytest.approx(10_000.0)

    def test_FaceTraverserStatic(self):
        assert Br.FaceTraverser.className() == "AcBrBrepFaceTraverser"
        assert Br.FaceTraverser.desc() is not None

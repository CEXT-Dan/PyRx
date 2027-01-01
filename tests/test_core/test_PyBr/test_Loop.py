from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestLoop:
    def test_LoopDefaultConstructor(self):
        assert isinstance(Br.Loop(), Br.Loop)

    def test_LoopFromFace(self, db_brep: Db.Database):
        face = Br.FaceTraverser(_brep(db_brep, "195e")).getFaces()[0]
        trav = Br.FaceLoopTraverser()
        trav.setFace(face)
        loop = trav.getLoop()
        assert isinstance(loop.getFace(), Br.Face)
        assert loop.getType() == Br.LoopType.kExterior

    def test_LoopStatic(self):
        assert Br.Loop.className() == "AcBrLoop"
        assert Br.Loop.desc() is not None

from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestFaceLoopTraverser:
    def test_FaceLoopTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        face = Br.FaceTraverser(brep).getFaces()[0]
        trav = Br.FaceLoopTraverser()
        trav.setFace(face)
        assert isinstance(trav.getFace(), Br.Face)
        assert isinstance(trav.getLoop(), Br.Loop)
        trav.setLoop(trav.getLoop())
        assert isinstance(trav.getLoop(), Br.Loop)
        trav.setFaceAndLoop(trav.getLoop())
        assert isinstance(trav.getFace(), Br.Face)
        shell_face = Br.ShellFaceTraverser()
        shell_face.setShellAndFace(face)
        trav.setFaceTraverser(shell_face)
        assert isinstance(trav.getFace(), Br.Face)

    def test_FaceLoopTraverserStatic(self):
        assert Br.FaceLoopTraverser.className() == "AcBrFaceLoopTraverser"
        assert Br.FaceLoopTraverser.desc() is not None

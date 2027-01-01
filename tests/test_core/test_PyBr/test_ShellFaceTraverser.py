from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestShellFaceTraverser:
    def test_ShellFaceTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        face = Br.FaceTraverser(brep).getFaces()[0]
        shell = Br.ShellTraverser(brep).getShells()[0]
        trav = Br.ShellFaceTraverser()
        trav.setShellAndFace(face)
        assert isinstance(trav.getShell(), Br.Shell)
        assert isinstance(trav.getFace(), Br.Face)
        trav.setShell(shell)
        assert isinstance(trav.getShell(), Br.Shell)
        trav.setFace(face)
        assert isinstance(trav.getFace(), Br.Face)
        complex_shell = Br.ComplexShellTraverser()
        complex_shell.setComplexAndShell(shell)
        trav.setShellTraverser(complex_shell)
        assert isinstance(trav.getShell(), Br.Shell)

    def test_ShellFaceTraverserStatic(self):
        assert Br.ShellFaceTraverser.className() == "AcBrShellFaceTraverser"
        assert Br.ShellFaceTraverser.desc() is not None

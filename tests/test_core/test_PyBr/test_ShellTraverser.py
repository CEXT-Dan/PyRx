from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestShellTraverser:
    def test_ShellTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        trav = Br.ShellTraverser()
        trav.setBrep(brep)
        assert isinstance(trav.getBrep(), Br.Brep)
        assert len(trav.getShells()) == 1
        assert isinstance(trav.getShell(), Br.Shell)
        assert len(Br.ShellTraverser(brep).getShells()) == 1
        shell = trav.getShells()[0]
        trav2 = Br.ShellTraverser()
        trav2.setBrepAndShell(shell)
        assert isinstance(trav2.getShell(), Br.Shell)
        trav2.setShell(shell)
        assert isinstance(trav2.getShell(), Br.Shell)

    def test_ShellTraverserStatic(self):
        assert Br.ShellTraverser.className() == "AcBrBrepShellTraverser"
        assert Br.ShellTraverser.desc() is not None

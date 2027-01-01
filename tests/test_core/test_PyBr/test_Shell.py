from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestShell:
    def test_ShellDefaultConstructor(self):
        assert isinstance(Br.Shell(), Br.Shell)

    def test_ShellFromTraverser(self, db_brep: Db.Database):
        shell = Br.ShellTraverser(_brep(db_brep, "195e")).getShells()[0]
        assert isinstance(shell.getComplex(), Br.Complex)
        assert shell.getType() == Br.ShellType.kShellExterior

    def test_ShellStatic(self):
        assert Br.Shell.className() == "AcBrShell"
        assert Br.Shell.desc() is not None

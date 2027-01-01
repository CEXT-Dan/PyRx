from __future__ import annotations

import pytest

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestComplexShellTraverser:
    def test_ComplexShellTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        shell = Br.ShellTraverser(brep).getShells()[0]
        trav = Br.ComplexShellTraverser()
        trav.setComplexAndShell(shell)
        assert isinstance(trav.getShell(), Br.Shell)
        assert isinstance(trav.getComplex(), Br.Complex)
        trav.setShell(shell)
        assert trav.getShell().getType() == Br.ShellType.kShellExterior
        trav.setComplex(trav.getComplex())
        assert isinstance(trav.getComplex(), Br.Complex)
        trav.setComplexTraverser(Br.ComplexTraverser(brep))
        assert isinstance(trav.getComplex(), Br.Complex)

    def test_ComplexShellTraverserStatic(self):
        assert Br.ComplexShellTraverser.className() == "AcBrComplexShellTraverser"
        assert Br.ComplexShellTraverser.desc() is not None

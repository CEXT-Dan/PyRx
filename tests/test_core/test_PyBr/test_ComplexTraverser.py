from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestComplexTraverser:
    def test_ComplexTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        trav = Br.ComplexTraverser()
        trav.setBrep(brep)
        assert isinstance(trav.getBrep(), Br.Brep)
        assert len(trav.getComplexs()) >= 1
        assert isinstance(trav.getComplex(), Br.Complex)
        assert isinstance(Br.ComplexTraverser(brep).getComplex(), Br.Complex)
        complex_ = trav.getComplexs()[0]
        trav2 = Br.ComplexTraverser()
        trav2.setBrepAndComplex(complex_)
        assert isinstance(trav2.getComplex(), Br.Complex)
        trav2.setComplex(complex_)
        assert isinstance(trav2.getComplex(), Br.Complex)

    def test_ComplexTraverserStatic(self):
        assert Br.ComplexTraverser.className() == "AcBrBrepComplexTraverser"
        assert Br.ComplexTraverser.desc() is not None

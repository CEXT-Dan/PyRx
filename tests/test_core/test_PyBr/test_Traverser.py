from __future__ import annotations

import pytest

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestTraverser:
    @pytest.mark.known_failure_BRX
    def test_TraverserIterationAndValidation(self, db_brep: Db.Database):
        trav = Br.EdgeTraverser(_brep(db_brep, "195e"))
        assert trav.done() is False
        count = 0
        while not trav.done():
            assert isinstance(trav.getEdge(), Br.Edge)
            count += 1
            trav.next()
        assert count == 12
        trav.restart()
        assert trav.done() is False
        trav.setValidationLevel(Br.ValidationLevel.kNoValidation)  # 1-arg only on acad
        assert trav.getValidationLevel() == Br.ValidationLevel.kNoValidation
        assert isinstance(trav.brepChanged(), bool)
        assert isinstance(trav.isEqualTo(Br.EdgeTraverser(_brep(db_brep, "195e"))), bool)
        assert trav.isNull() is False

    def test_TraverserStaticOnDerived(self):
        assert Br.EdgeTraverser.className() == "AcBrBrepEdgeTraverser"
        assert Br.EdgeTraverser.desc() is not None
        with pytest.raises(Exception):
            Br.Traverser()  # noqa: B018 - no_init by design

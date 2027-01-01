from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestEdgeTraverser:
    def test_EdgeTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        trav = Br.EdgeTraverser()
        trav.setBrep(brep)
        assert isinstance(trav.getBrep(), Br.Brep)
        assert len(trav.getEdges()) == 12
        assert isinstance(trav.getEdge(), Br.Edge)
        assert len(Br.EdgeTraverser(brep).getEdges()) == 12
        edge = trav.getEdges()[0]
        trav2 = Br.EdgeTraverser()
        trav2.setBrepAndEdge(edge)
        assert isinstance(trav2.getEdge(), Br.Edge)
        trav2.setEdge(edge)
        assert isinstance(trav2.getEdge(), Br.Edge)

    def test_EdgeTraverserStatic(self):
        assert Br.EdgeTraverser.className() == "AcBrBrepEdgeTraverser"
        assert Br.EdgeTraverser.desc() is not None

from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestVertexTraverser:
    def test_VertexTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        trav = Br.VertexTraverser()
        trav.setBrep(brep)
        assert isinstance(trav.getBrep(), Br.Brep)
        assert len(trav.getVertexs()) == 8
        assert isinstance(trav.getVertex(), Br.Vertex)
        assert len(Br.VertexTraverser(brep).getVertexs()) == 8
        vertex = trav.getVertexs()[0]
        trav2 = Br.VertexTraverser()
        trav2.setBrepAndVertex(vertex)
        assert isinstance(trav2.getVertex(), Br.Vertex)
        trav2.setVertex(vertex)
        assert isinstance(trav2.getVertex(), Br.Vertex)

    def test_VertexTraverserStatic(self):
        assert Br.VertexTraverser.className() == "AcBrBrepVertexTraverser"
        assert Br.VertexTraverser.desc() is not None

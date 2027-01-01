from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestVertexEdgeTraverser:
    def test_VertexEdgeTraverser(self, db_brep: Db.Database):
        edge = Br.EdgeTraverser(_brep(db_brep, "195e")).getEdges()[0]
        trav = Br.VertexEdgeTraverser()
        trav.setVertex(edge.getVertex1())
        assert isinstance(trav.getVertex(), Br.Vertex)
        trav.setEdge(edge)
        assert isinstance(trav.getEdge(), Br.Edge)

    def test_VertexEdgeTraverserStatic(self):
        assert Br.VertexEdgeTraverser.className() == "AcBrVertexEdgeTraverser"
        assert Br.VertexEdgeTraverser.desc() is not None

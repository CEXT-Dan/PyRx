from __future__ import annotations

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestVertex:
    def test_VertexDefaultConstructor(self):
        assert isinstance(Br.Vertex(), Br.Vertex)

    def test_VertexFromTraverser(self, db_brep: Db.Database):
        vertex = Br.VertexTraverser(_brep(db_brep, "195e")).getVertexs()[0]
        assert isinstance(vertex.getPoint(), Ge.Point3d)

    def test_VertexStatic(self):
        assert Br.Vertex.className() == "AcBrVertex"
        assert Br.Vertex.desc() is not None

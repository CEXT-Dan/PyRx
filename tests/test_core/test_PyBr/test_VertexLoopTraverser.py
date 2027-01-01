from __future__ import annotations

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestVertexLoopTraverser:
    def test_VertexLoopTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        face = Br.FaceTraverser(brep).getFaces()[0]
        face_loop = Br.FaceLoopTraverser()
        face_loop.setFace(face)
        loop_vertex = Br.LoopVertexTraverser()
        loop_vertex.setLoop(face_loop.getLoop())
        trav = Br.VertexLoopTraverser()
        trav.setVertexAndLoop(loop_vertex)
        assert isinstance(trav.getVertex(), Br.Vertex)
        assert isinstance(trav.getLoop(), Br.Loop)
        trav.setVertex(trav.getVertex())
        trav.setLoop(trav.getLoop())
        assert isinstance(trav.getVertex(), Br.Vertex)

    def test_VertexLoopTraverserStatic(self):
        assert Br.VertexLoopTraverser.className() == "AcBrVertexLoopTraverser"
        assert Br.VertexLoopTraverser.desc() is not None

from __future__ import annotations

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestLoopVertexTraverser:
    def test_LoopVertexTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        face = Br.FaceTraverser(brep).getFaces()[0]
        face_loop = Br.FaceLoopTraverser()
        face_loop.setFace(face)
        trav = Br.LoopVertexTraverser()
        trav.setLoop(face_loop.getLoop())
        assert isinstance(trav.getLoop(), Br.Loop)
        assert isinstance(trav.getVertex(), Br.Vertex)
        assert isinstance(trav.getParamPoint(), Ge.Point2d)
        trav.setVertex(trav.getVertex())
        assert isinstance(trav.getVertex(), Br.Vertex)
        vertex_loop = Br.VertexLoopTraverser()
        vertex_loop.setVertexAndLoop(trav)
        trav.setLoopAndVertex(vertex_loop)
        assert isinstance(trav.getLoop(), Br.Loop)
        trav.setLoopTraverser(face_loop)
        assert isinstance(trav.getLoop(), Br.Loop)

    def test_LoopVertexTraverserStatic(self):
        assert Br.LoopVertexTraverser.className() == "AcBrLoopVertexTraverser"
        assert Br.LoopVertexTraverser.desc() is not None

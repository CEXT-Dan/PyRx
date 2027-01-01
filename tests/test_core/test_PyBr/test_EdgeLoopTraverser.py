from __future__ import annotations

import pytest

from pyrx import Br, Db


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestEdgeLoopTraverser:
    @pytest.mark.known_failure_BRX
    def test_EdgeLoopTraverser(self, db_brep: Db.Database):
        brep = _brep(db_brep, "195e")
        face = Br.FaceTraverser(brep).getFaces()[0]
        face_loop = Br.FaceLoopTraverser()
        face_loop.setFace(face)
        loop = face_loop.getLoop()
        loop_edge = Br.LoopEdgeTraverser()
        loop_edge.setLoop(loop)
        edge = loop_edge.getEdge()
        trav = Br.EdgeLoopTraverser()
        trav.setEdgeAndLoop(loop_edge)
        assert isinstance(trav.getEdge(), Br.Edge)
        assert isinstance(trav.getLoop(), Br.Loop)
        trav.setEdge(edge)
        assert trav.getEdge().getCurveType() is not None
        trav.setLoop(loop)
        assert isinstance(trav.getLoop(), Br.Loop)
        vertex_edge = Br.VertexEdgeTraverser()
        vertex_edge.setVertex(edge.getVertex1())
        vertex_edge.setEdge(edge)
        trav.setVertexAndEdge(vertex_edge)  # acad proof: _BRXTARGET270 guard deferred
        assert isinstance(trav.getEdge(), Br.Edge)

    def test_EdgeLoopTraverserStatic(self):
        assert Br.EdgeLoopTraverser.className() == "AcBrEdgeLoopTraverser"
        assert Br.EdgeLoopTraverser.desc() is not None

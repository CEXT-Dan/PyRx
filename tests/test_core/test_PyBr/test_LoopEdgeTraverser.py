from __future__ import annotations

import pytest

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


def _loop_edge(db: Db.Database, handle: str) -> Br.LoopEdgeTraverser:
    face = Br.FaceTraverser(_brep(db, handle)).getFaces()[0]
    face_loop = Br.FaceLoopTraverser()
    face_loop.setFace(face)
    trav = Br.LoopEdgeTraverser()
    trav.setLoop(face_loop.getLoop())
    return trav


class TestLoopEdgeTraverser:
    @pytest.mark.known_failure_BRX
    def test_LoopEdgeTraverser(self, db_brep: Db.Database):
        trav = _loop_edge(db_brep, "195e")
        assert isinstance(trav.getEdge(), Br.Edge)
        assert isinstance(trav.getLoop(), Br.Loop)
        assert isinstance(trav.getEdgeOrientToLoop(), bool)
        assert isinstance(trav.getParamCurve(), Ge.Curve2d)
        assert isinstance(trav.getOrientedCurve(), Ge.Curve3d)
        assert isinstance(trav.getParamCurveAsNurb(), Ge.NurbCurve2d)
        assert isinstance(trav.getOrientedCurveAsNurb(), Ge.NurbCurve3d)
        trav.setLoop(trav.getLoop())
        trav.setEdge(trav.getEdge())
        edge_loop = Br.EdgeLoopTraverser()
        edge_loop.setEdgeAndLoop(trav)
        trav.setLoopAndEdge(edge_loop)
        assert isinstance(trav.getEdge(), Br.Edge)
        face_loop = Br.FaceLoopTraverser()
        face_loop.setFace(Br.FaceTraverser(_brep(db_brep, "195e")).getFaces()[0])
        trav.setLoopTraverser(face_loop)
        assert isinstance(trav.getLoop(), Br.Loop)

    def test_LoopEdgeTraverserStatic(self):
        assert Br.LoopEdgeTraverser.className() == "AcBrLoopEdgeTraverser"
        assert Br.LoopEdgeTraverser.desc() is not None

from __future__ import annotations

from typing import List, Tuple

import pytest

from pyrx import Db, Ge


def _open_pe(db: Db.Database, handle: str, entity_type: type) -> Tuple[Db.Entity, Db.AssocPersSubentIdPE]:
    obj_id = db.getObjectId(False, Db.Handle(handle))
    assert obj_id.isNull() == False
    entity = entity_type(obj_id)
    pe = Db.AssocPersSubentIdPE(entity.queryX(Db.AssocPersSubentIdPE.desc()))
    return entity, pe


class TestAssocPersSubentIdPE:

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_soid3d_subent_geometry(self, db_subentpe: Db.Database):
        objHnd = Db.Handle("26c")
        objId = db_subentpe.getObjectId(False, objHnd)
        assert objId.isNull() == False
        solid = Db.Solid3d(objId)
        pe = Db.AssocPersSubentIdPE(solid.queryX(Db.AssocPersSubentIdPE.desc()))

        vertexs: List[Ge.Point3d] = list()
        edges: List[Ge.Curve3d] = list()
        faces: List[Ge.Surface] = list()

        for vtx in pe.getAllSubentities(solid, Db.SubentType.kVertexSubentType):
            vertexs.append(pe.getVertexSubentityGeometry(solid, vtx))

        for edge in pe.getAllSubentities(solid, Db.SubentType.kEdgeSubentType):
            edges.append(pe.getEdgeSubentityGeometry(solid, edge))

        for face in pe.getAllSubentities(solid, Db.SubentType.kFaceSubentType):
            faces.append(pe.getFaceSubentityGeometry(solid, face))

        assert len(vertexs) == 8
        assert len(edges) == 12
        assert len(faces) == 6

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_cylinder_subent_geometry(self, db_subentpe: Db.Database):
        cylinder, pe = _open_pe(db_subentpe, "295", Db.Solid3d)

        vertices = pe.getAllSubentities(cylinder, Db.SubentType.kVertexSubentType)
        edges = pe.getAllSubentities(cylinder, Db.SubentType.kEdgeSubentType)
        faces = pe.getAllSubentities(cylinder, Db.SubentType.kFaceSubentType)

        # A closed cylinder has two circular edges (top/bottom) and three
        # faces (top disk, bottom disk, cylindrical side), but no vertices.
        assert len(vertices) == 0
        assert len(edges) == 2
        assert len(faces) == 3

        for edge in edges:
            assert isinstance(pe.getEdgeSubentityGeometry(cylinder, edge), Ge.Curve3d)
        for face in faces:
            assert isinstance(pe.getFaceSubentityGeometry(cylinder, face), Ge.Surface)
        for edge in edges:
            geometry = pe.getSubentityGeometry(cylinder, edge)
            assert isinstance(geometry, Ge.Entity3d)

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_region_subent_geometry(self, db_subentpe: Db.Database):
        region, pe = _open_pe(db_subentpe, "28d", Db.Region)

        vertices = pe.getAllSubentities(region, Db.SubentType.kVertexSubentType)
        edges = pe.getAllSubentities(region, Db.SubentType.kEdgeSubentType)
        faces = pe.getAllSubentities(region, Db.SubentType.kFaceSubentType)

        assert len(vertices) >= 1
        assert len(edges) >= 1
        assert len(faces) >= 1

        for vertex in vertices:
            assert isinstance(pe.getVertexSubentityGeometry(region, vertex), Ge.Point3d)
        for edge in edges:
            assert isinstance(pe.getEdgeSubentityGeometry(region, edge), Ge.Curve3d)
        for face in faces:
            assert isinstance(pe.getFaceSubentityGeometry(region, face), Ge.Surface)

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_get_all_subentities_rx_class_overload(self, db_subentpe: Db.Database):
        solid, pe = _open_pe(db_subentpe, "26c", Db.Solid3d)

        # The RxClass overload takes an AcRxClass (e.g. from .desc()), not a
        # plain RxObject. The 3d-solid PE may answer with a list or with
        # eNotImplemented; either way the RxClass argument must convert.
        try:
            subentities = pe.getAllSubentities(solid, Db.Solid3d.desc())
        except RuntimeError:
            subentities = None
        if subentities is not None:
            assert all(isinstance(item, Db.SubentId) for item in subentities)

        # A plain RxObject (the PE itself) must not satisfy either overload.
        with pytest.raises(TypeError):
            pe.getAllSubentities(solid, pe)  # type: ignore[arg-type]

    @staticmethod
    def _fresh_box_pe() -> Tuple[Db.Solid3d, Db.AssocPersSubentIdPE]:
        solid = Db.Solid3d()
        solid.createBox(10, 10, 10)
        pe = Db.AssocPersSubentIdPE(solid.queryX(Db.AssocPersSubentIdPE.desc()))
        return solid, pe

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_set_vertex_subentity_geometry(self):
        # The 3d-solid PE does not individually edit ShapeManager geometry:
        # it returns eNotApplicable. Assert the binding converts the
        # arguments and propagates that status instead of a round-trip.
        solid, pe = self._fresh_box_pe()
        vertices = pe.getAllSubentities(solid, Db.SubentType.kVertexSubentType)
        assert len(vertices) == 8

        moved = pe.getVertexSubentityGeometry(solid, vertices[0]) + Ge.Vector3d(1, 0, 0)
        with pytest.raises(Db.ErrorStatusException) as excinfo:
            pe.setVertexSubentityGeometry(solid, vertices[0], moved)
        assert excinfo.value.code == Db.ErrorStatus.eNotApplicable

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_set_edge_subentity_geometry(self):
        solid, pe = self._fresh_box_pe()
        edges = pe.getAllSubentities(solid, Db.SubentType.kEdgeSubentType)
        assert len(edges) == 12

        start_id, end_id, _ = pe.getEdgeVertexSubentities(solid, edges[0])
        segment = Ge.LineSeg3d(
            pe.getVertexSubentityGeometry(solid, start_id),
            pe.getVertexSubentityGeometry(solid, end_id),
        )

        # See test_set_vertex_subentity_geometry: the 3d-solid PE returns
        # eNotApplicable for setters.
        with pytest.raises(Db.ErrorStatusException) as excinfo:
            pe.setEdgeSubentityGeometry(solid, edges[0], segment)
        assert excinfo.value.code == Db.ErrorStatus.eNotApplicable

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_set_face_subentity_geometry(self):
        solid, pe = self._fresh_box_pe()
        faces = pe.getAllSubentities(solid, Db.SubentType.kFaceSubentType)
        assert len(faces) == 6

        original = pe.getFaceSubentityGeometry(solid, faces[0])

        # See test_set_vertex_subentity_geometry: the 3d-solid PE returns
        # eNotApplicable for setters.
        with pytest.raises(Db.ErrorStatusException) as excinfo:
            pe.setFaceSubentityGeometry(solid, faces[0], original)
        assert excinfo.value.code == Db.ErrorStatus.eNotApplicable

    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    @pytest.mark.known_failure_ZRX
    def test_set_subentity_geometry(self):
        solid, pe = self._fresh_box_pe()
        vertices = pe.getAllSubentities(solid, Db.SubentType.kVertexSubentType)
        assert len(vertices) == 8

        moved = pe.getVertexSubentityGeometry(solid, vertices[0]) + Ge.Vector3d(0, 1, 0)

        # See test_set_vertex_subentity_geometry: the 3d-solid PE returns
        # eNotApplicable for setters.
        with pytest.raises(Db.ErrorStatusException) as excinfo:
            pe.setSubentityGeometry(solid, vertices[0], Ge.Position3d(moved))
        assert excinfo.value.code == Db.ErrorStatus.eNotApplicable

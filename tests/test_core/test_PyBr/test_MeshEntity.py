from __future__ import annotations

from pyrx import Br


class TestMeshEntity:
    # getEntityAssociated / validation level / brepChanged deferred:
    # Phase 0 probe found no mesh data in TestBrep.dwg (15x AcDb3dSolid only),
    # so no populated derived instance is available.
    def test_MeshEntityDerivedInstance(self):
        mesh = Br.Mesh2d()
        assert isinstance(mesh, Br.MeshEntity)
        assert isinstance(mesh.isNull(), bool)
        assert isinstance(mesh.isEqualTo(Br.Mesh2d()), bool)

    def test_MeshEntityStatic(self):
        assert Br.MeshEntity.className() == "AcBrMeshEntity"
        assert Br.MeshEntity.desc() is not None

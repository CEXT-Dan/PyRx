from __future__ import annotations

import pytest

from pyrx import Br


class TestMesh:
    def test_MeshStatic(self):
        assert Br.Mesh.className() == "AcBrMesh"
        assert Br.Mesh.desc() is not None

    def test_MeshDerivedInstance(self):
        assert isinstance(Br.Mesh2d(), Br.Mesh)
        with pytest.raises(Exception):
            Br.Mesh()  # noqa: B018 - no_init by design

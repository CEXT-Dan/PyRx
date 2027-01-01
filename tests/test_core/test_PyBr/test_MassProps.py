from __future__ import annotations

import pytest

from pyrx import Br, Db, Ge


def _brep(db: Db.Database, handle: str) -> Br.Brep:
    return Br.Brep(Db.Entity(db.getObjectId(False, Db.Handle(handle))))


class TestMassProps:
    def test_MassPropsAccessorsOnCube(self, db_brep: Db.Database):
        props = _brep(db_brep, "195e").getMassProps(1.0)[0]
        assert isinstance(props, Br.MassProps)
        assert props.volume() == pytest.approx(1_000_000.0, rel=1e-6)
        assert props.mass() == pytest.approx(props.volume(), rel=1e-6)
        assert isinstance(props.centroid(), Ge.Point3d)
        for values in (
            props.radiiGyration(),
            props.momInertia(),
            props.prodInertia(),
            props.prinMoments(),
        ):
            assert len(values) == 3
            assert all(isinstance(v, float) for v in values)
        axes = props.prinAxes()
        assert len(axes) == 3
        assert all(isinstance(a, Ge.Vector3d) for a in axes)

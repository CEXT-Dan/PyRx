from __future__ import annotations

import pytest

from pyrx import Db, Ge


class TestCore:
    @staticmethod
    def _erase_entity(entity_id: Db.ObjectId) -> None:
        entity = Db.Entity(entity_id, Db.OpenMode.kForWrite)
        entity.erase()
        entity.close()

    def test_activeDatabaseArray(self):
        dbs = Db.Core.activeDatabaseArray()
        assert len(dbs) > 0
        assert all(isinstance(db, Db.Database) for db in dbs)
        assert all(not db.modelSpaceId().isNull() for db in dbs)

    def test_convertAcDbCurveToGelibCurve_line(self):
        # convertAcDbCurveToGelibCurve returns a generic Ge.Curve3d wrapper;
        # downcast to LineSeg3d to check the geometry.
        line = Db.Line(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 0, 0))
        ge_curve = Db.Core.convertAcDbCurveToGelibCurve(line)
        assert isinstance(ge_curve, Ge.Curve3d)
        assert ge_curve.type() == Ge.EntityId.kLineSeg3d
        seg = Ge.LineSeg3d.cast(ge_curve)
        assert seg.startPoint() == Ge.Point3d(0, 0, 0)
        assert seg.endPoint() == Ge.Point3d(100, 0, 0)

    def test_convertAcDbCurveToGelibCurve_line_with_tol(self):
        line = Db.Line(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 0, 0))
        ge_curve = Db.Core.convertAcDbCurveToGelibCurve(line, Ge.Tol())
        assert ge_curve.type() == Ge.EntityId.kLineSeg3d
        seg = Ge.LineSeg3d.cast(ge_curve)
        assert seg.startPoint() == Ge.Point3d(0, 0, 0)
        assert seg.endPoint() == Ge.Point3d(100, 0, 0)

    def test_convertAcDbCurveToGelibCurve_arc(self):
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        ge_curve = Db.Core.convertAcDbCurveToGelibCurve(arc)
        assert ge_curve.type() == Ge.EntityId.kCircArc3d
        carc = Ge.CircArc3d.cast(ge_curve)
        assert carc.center() == Ge.Point3d(50, 0, 0)
        assert carc.radius() == pytest.approx(50.0)

    def test_dictAdd(self):
        # entMakeX creates an ownerless object; dictAdd must add that object
        # (not the dictionary itself) under the given key.
        db = Db.curDb()
        nod_id = Db.Core.namedObjDict()
        assert not nod_id.isNull()
        key = "PyRxCoreDictAddProbe"
        # Clean up a leftover from a previous failed run, if any.
        Db.Core.dictRemove(nod_id, key)
        new_id = Db.Core.entMakeX(
            [(0, "XRECORD"), (100, "AcDbXrecord"), (1, "PyRxCoreDictAdd")]
        )
        assert not new_id.isNull()
        assert Db.Core.dictAdd(nod_id, key, new_id) == True
        nod = Db.Dictionary(nod_id)
        assert nod.has(key) == True
        assert nod.getAt(key) == new_id
        nod.close()
        assert Db.Core.dictRemove(nod_id, key) == True
        nod = Db.Dictionary(nod_id)
        assert nod.has(key) == False
        nod.close()
        # dictRemove drops ownership; erase the now-ownerless Xrecord.
        obj = Db.DbObject(new_id, Db.OpenMode.kForWrite)
        obj.erase()
        obj.close()

    def test_entGetX_one_argument(self):
        db = Db.curDb()
        line = Db.Line(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 0, 0))
        line.setDatabaseDefaults()
        line_id = db.addToModelspace(line)
        assert not line_id.isNull()
        line.close()
        try:
            result = Db.Core.entGetX(line_id)
            assert isinstance(result, list)
            assert (0, "LINE") in result
        finally:
            self._erase_entity(line_id)

    def test_entGetX_two_arguments(self):
        db = Db.curDb()
        line = Db.Line(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 0, 0))
        line.setDatabaseDefaults()
        line_id = db.addToModelspace(line)
        assert not line_id.isNull()
        line.close()
        try:
            # RTSTR (5005) "*" matches all extended entity data, as in entGetX1.
            result = Db.Core.entGetX(line_id, [(5005, "*")])
            assert isinstance(result, list)
            assert (0, "LINE") in result
        finally:
            self._erase_entity(line_id)

    @pytest.mark.known_failure_BRX  # textFind* throw PyNotimplementedByHost on BRX V27
    def test_textFind(self):
        db = Db.curDb()
        marker = "PyRxCoreTextFindProbe"
        text = Db.Text(Ge.Point3d(0, 0, 0), marker)
        text.setDatabaseDefaults()
        text_id = db.addToModelspace(text)
        assert not text_id.isNull()
        text.close()
        line = Db.Line(Ge.Point3d(0, 0, 0), Ge.Point3d(10, 0, 0))
        line.setDatabaseDefaults()
        line_id = db.addToModelspace(line)
        assert not line_id.isNull()
        line.close()
        try:
            assert text_id in Db.Core.textFind(db, marker)
            assert text_id in Db.Core.textFind(
                db, marker, Db.TextFindOptions.kAC_SRCH_TEXT
            )
            # 5-arg form: replaceString is the marker itself (no-op), and the
            # search must be restricted to selSet.
            assert text_id in Db.Core.textFind(
                db, marker, marker, Db.TextFindOptions.kAC_SRCH_TEXT, [text_id]
            )
            assert text_id not in Db.Core.textFind(
                db, marker, marker, Db.TextFindOptions.kAC_SRCH_TEXT, [line_id]
            )
        finally:
            self._erase_entity(text_id)
            self._erase_entity(line_id)

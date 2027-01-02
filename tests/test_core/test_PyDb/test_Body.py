from __future__ import annotations

from pyrx import Db, Rx


class TestBody:

    def test_create_default_is_null(self):
        """A default-constructed Body is a null body."""
        body = Db.Body()
        assert isinstance(body, Db.Body)
        assert body.isNull() == True
        assert body.numChanges() == 0
        assert isinstance(body.usesGraphicsCache(), bool)

    def test_class_info(self):
        assert Db.Body.className() == "AcDbBody"
        desc = Db.Body.desc()
        assert isinstance(desc, Rx.RxClass)
        assert desc.isDerivedFrom(Db.Entity.desc())

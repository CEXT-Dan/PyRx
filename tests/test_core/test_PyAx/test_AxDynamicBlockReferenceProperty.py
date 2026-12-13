from __future__ import annotations

import pytest

from pyrx import Ax, Db


class TestAxDynamicBlockReferenceProperty:

    def get_dynamic_block(self, db: Db.Database):
        objHnd = Db.Handle("70c")
        objId = db.getObjectId(False, objHnd)
        assert objId.isDerivedFrom(Db.BlockReference.desc())
        return Ax.AcadBlockReference.cast(objId.acadObject())

    @pytest.mark.known_failure_GRX
    def test_get(self, db_dynblock: Db.Database):
        values = [
            "Limit Switch NO",
            "Limit Switch Held Closed",
            "Limit Switch NC",
            "Limit Switch Held Open",
        ]
        blkref = self.get_dynamic_block(db_dynblock)
        count = 0
        for prop in blkref.dynamicBlockProperties():
            for val in prop.allowedValues():
                count += 1
                assert str(val.toString()) in values
        assert count == 4

    def test_set(self, db_dynblock: Db.Database):

        val = Db.EvalVariant("Limit Switch Held Closed")

        blkref = self.get_dynamic_block(db_dynblock)
        for prop in blkref.dynamicBlockProperties():
            prop.setValue(val)
            break

        for prop in blkref.dynamicBlockProperties():
            assert prop.value() == val
            break

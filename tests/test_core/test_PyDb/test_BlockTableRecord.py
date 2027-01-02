from __future__ import annotations

import pytest
import wx

from pyrx import Db, Ge


class TestBlockTableRecord:

    def test_append_entitie(self):
        db = Db.curDb()
        model = db.modelSpace(Db.OpenMode.kForWrite)
        newobj = Db.Point(Ge.Point3d(0, 0, 0))
        id = model.appendAcDbEntity(newobj)
        assert id.isNull() == False

    def test_append_entities(self):
        db = Db.curDb()
        model = db.modelSpace(Db.OpenMode.kForWrite)
        newobjs = []
        newobjs.append(Db.Point(Ge.Point3d(0, 0, 0)))
        newobjs.append(Db.Point(Ge.Point3d(0, 0, 0)))
        ids = model.appendAcDbEntities(newobjs)
        assert len(ids) == 2

    def test_effective_name(self, db_dynblock: Db.Database):
        bt = Db.BlockTable(db_dynblock.blockTableId())
        for id in bt.toDict().values():
            btr = Db.BlockTableRecord(id)
            if btr.isLayout():
                continue
            assert "*" not in btr.effectiveName()

    @pytest.mark.known_failure_ZRX  # fails on side database?
    def test_visibleObjectIds(self, db_dynblock: Db.Database):
        objHnd = Db.Handle("70c")
        objId = db_dynblock.getObjectId(False, objHnd)
        assert objId.isNull() is False
        dynref = Db.DynBlockReference(objId)
        assert dynref.isDynamicBlock() is True
        btr = Db.BlockTableRecord(dynref.anonymousBlockTableRecord())
        assert len(btr.objectIds()) == 8
        assert len(btr.visibleObjectIds()) == 5

    def test_block_icon(self, db_06457: Db.Database):
        for name, id in db_06457.getBlocks().items():
            if name.casefold() == "N".casefold():
                btr = Db.BlockTableRecord(id)
                bmp: wx.Bitmap = btr.getPreviewIcon()
                assert bmp.IsOk() is True
                return
        assert False

    """Tests for SymbolTableRecord class (abstract base class)"""

    @pytest.mark.known_failure_BRX
    def test_symbol_table_record_name_methods(self):
        # Create a mock symbol table record instance
        # Note: Since SymbolTableRecord is abstract, we'll test with BlockTableRecord
        btr = Db.BlockTableRecord()

        # Test setName and getName
        test_name = "TestBlock"
        btr.setName(test_name)
        assert btr.getName() == test_name
        assert btr.name() == test_name

        # Test isRenamable (should return True for most cases)
        assert isinstance(btr.isRenamable(), (bool, int))

    def test_symbol_table_record_dependency_methods(self):
        btr = Db.BlockTableRecord()

        # Test isDependent and isResolved methods
        # These will depend on the specific context, but we can at least verify they return booleans
        assert isinstance(btr.isDependent(), (bool, int))
        assert isinstance(btr.isResolved(), (bool, int))

    def test_block_table_record_origin_methods(self):
        btr = Db.BlockTableRecord()
        origin = Ge.Point3d(10, 10, 0)
        btr.setOrigin(origin)
        assert btr.origin() == origin

    @pytest.mark.known_failure_BRX
    def test_block_table_record_is_renamable(self):
        btr = Db.BlockTableRecord()

        # Test setName and getName
        test_name = "TestBlock"
        btr.setName(test_name)
        assert btr.getName() == test_name
        assert btr.name() == test_name

        # Test isRenamable (should return True for most cases)
        assert isinstance(btr.isRenamable(), (bool, int))

    def test_block_table_record_name_methods(self):
        btr = Db.BlockTableRecord()

        # Test setName and getName
        test_name = "TestBlock"
        btr.setName(test_name)
        assert btr.getName() == test_name
        assert btr.name() == test_name

    def test_block_table_record_dependency_methods(self):
        btr = Db.BlockTableRecord()

        # Test dependency methods
        assert isinstance(btr.isDependent(), (bool, int))
        assert isinstance(btr.isResolved(), (bool, int))

    def test_block_table_record_anonymous_method(self):
        btr = Db.BlockTableRecord()
        assert isinstance(btr.isAnonymous(), (bool, int))

    def test_block_table_record_explodable_method(self):
        btr = Db.BlockTableRecord()
        assert isinstance(btr.explodable(), (bool, int))

    def test_block_table_record_attribute_definitions(self):
        btr = Db.BlockTableRecord()
        assert isinstance(btr.hasAttributeDefinitions(), (bool, int))

    def test_block_table_record_xref_methods(self):
        btr = Db.BlockTableRecord()

        # Test xref-related methods
        assert isinstance(btr.isFromExternalReference(), (bool, int))
        assert isinstance(btr.isFromOverlayReference(), (bool, int))
        assert isinstance(btr.isUnloaded(), (bool, int))

    def test_block_table_record_layout_methods(self):
        btr = Db.BlockTableRecord()
        assert isinstance(btr.isLayout(), (bool, int))

    def test_block_table_record_scaling_methods(self):
        btr = Db.BlockTableRecord()
        # Test block scaling - should return either kAny or kUniform
        scale_type = btr.blockScaling()  # noqa: F841
        # Verify it's one of the expected values (kAny, kUniform)
        # These are likely constants that would be defined in PyDb namespace

    def test_block_table_record_insert_units(self):
        btr = Db.BlockTableRecord()

        # Test block insert units method
        units = btr.blockInsertUnits()  # noqa: F841
        # Should return a UnitsValue or kUnitsUndefined

    def test_block_table_record_comments_methods(self):
        btr = Db.BlockTableRecord()

        # Test comments methods
        test_comment = "Test comment for block"
        btr.setComments(test_comment)
        assert btr.comments() == test_comment

    def test_block_table_record_path_name_methods(self):
        btr = Db.BlockTableRecord()

        # Test path name (xref related) methods
        path = btr.pathName()  # noqa: F841
        # Should return string or empty string for non-xrefs

    def test_block_table_record_preview_icon_methods(self):
        btr = Db.BlockTableRecord()

        # Test preview icon methods (should return bool)
        assert isinstance(btr.hasPreviewIcon(), (bool, int))

    def test_block_table_record_layout_id_methods(self):
        db = Db.curDb()
        btr = Db.BlockTableRecord(db.modelSpaceId())

        # Test layout id method
        layout_id = btr.getLayoutId()
        assert layout_id.isNull() == False
        # Should return ObjectId or None

    def test_block_table_record_class_info(self):
        """Test class information methods"""
        # Test className method
        assert isinstance(Db.BlockTableRecord.className(), str)

        # Test desc method
        desc = Db.BlockTableRecord.desc()
        assert desc.isDerivedFrom(Db.BlockTableRecord.desc())

        # Test cast static method (test with a dummy object if needed)
        # This might require creating an actual instance to test casting

    def test_block_table_record_object_id_methods(self):
        db = Db.curDb()
        btr = Db.BlockTableRecord(db.modelSpaceId())

        # Test object id methods (should return lists or arrays)
        obj_ids = btr.objectIds()
        assert isinstance(obj_ids, list)

        # Test with specific class filter
        entity_obj_ids = btr.objectIds(Db.Entity.desc())
        assert isinstance(entity_obj_ids, list)

        entity_obj_ids = btr.objectIds([Db.Entity.desc()])
        assert isinstance(entity_obj_ids, list)

    def test_block_table_record_iterable(self):
        """Test that BlockTableRecord can be iterated over"""
        db = Db.curDb()
        btr = Db.BlockTableRecord(db.modelSpaceId())

        # Test __iter__ method - should return an iterator
        iterator = iter(btr)
        assert hasattr(iterator, "__next__")

    def test_block_table_record_xref_status(self):
        btr = Db.BlockTableRecord()

        # Test xref status method (should return XrefStatus enum)
        status = btr.xrefStatus()
        assert status is not None

    def test_block_table_record_set_is_unloaded(self):
        """Test the setIsUnloaded method"""
        btr = Db.BlockTableRecord()

        # Test setting unloaded state (should not raise exceptions)
        btr.setIsUnloaded(True)
        btr.setIsUnloaded(False)

    def test_block_table_record_set_explodable(self):
        """Test the setExplodable method"""
        btr = Db.BlockTableRecord()

        # Test setting explodable (should not raise exceptions)
        btr.setExplodable(True)
        btr.setExplodable(False)

    def test_block_table_record_set_path_name(self):
        """Test the setPathName method"""
        btr = Db.BlockTableRecord()

        # Test setting path name (should not raise exceptions)
        btr.setPathName("test_path.dwg")

    def test_block_table_record_set_comments(self):
        """Test the setComments method"""
        btr = Db.BlockTableRecord()

        # Test setting comments (should not raise exceptions)
        btr.setComments("test comment")

    def test_block_table_record_set_origin(self):
        """Test the setOrigin method"""
        btr = Db.BlockTableRecord()

        # Test setting origin
        new_origin = Ge.Point3d(5, 5, 0)
        btr.setOrigin(new_origin)
        assert btr.origin() == new_origin

    def test_block_table_record_set_block_scaling(self):
        """Test the setBlockScaling method"""
        btr = Db.BlockTableRecord()

        # Test setting block scaling (should not raise exceptions)
        btr.setBlockScaling(Db.BlockScaling.kAny)
        btr.setBlockScaling(Db.BlockScaling.kUniform)

    def test_block_table_record_set_block_insert_units(self):
        """Test the setBlockInsertUnits method"""
        btr = Db.BlockTableRecord()

        # Test setting insert units (should not raise exceptions)
        btr.setBlockInsertUnits(Db.UnitsValue.kUnitsUndefined)

    def test_block_table_record_get_block_references(self, db_06457: Db.Database):
        """Test the getBlockReferences method, including the 0-arg form."""
        btr = Db.BlockTableRecord(db_06457.modelSpaceId())
        refs = btr.getBlockReferences()
        assert isinstance(refs, list)
        assert all(isinstance(r, Db.BlockReference) for r in refs)
        refs_with_mode = btr.getBlockReferences(Db.OpenMode.kForRead)
        assert len(refs_with_mode) == len(refs)

    def test_block_table_record_get_block_reference_ids(self, db_06457: Db.Database):
        """Test getBlockReferenceIds with 0, 1 and 2 arguments (SDK defaults)."""
        btr = Db.BlockTableRecord(db_06457.modelSpaceId())
        ids0 = btr.getBlockReferenceIds()
        ids1 = btr.getBlockReferenceIds(True)
        ids2 = btr.getBlockReferenceIds(True, False)
        assert isinstance(ids0, list)
        assert ids0 == ids1 == ids2
        assert isinstance(btr.getErasedBlockReferenceIds(), list)

    def test_getSortentsTable_defaults(self):
        """1-arg form defaults createIfNecessary to False."""
        model = Db.BlockTableRecord(Db.curDb().modelSpaceId())
        created = model.getSortentsTable(Db.OpenMode.kForWrite, True)
        created.close()
        one_arg = model.getSortentsTable(Db.OpenMode.kForWrite)
        assert isinstance(one_arg, Db.SortentsTable)
        one_arg.close()

    def test_openBlockBeginEnd_defaults(self):
        """openBlockBegin/openBlockEnd return the opened object, defaulting to kForRead."""
        btr = Db.BlockTableRecord(Db.curDb().modelSpaceId())
        begin = btr.openBlockBegin()
        assert isinstance(begin, Db.BlockBegin)
        assert not begin.objectId().isNull()
        assert isinstance(btr.openBlockBegin(Db.OpenMode.kForRead), Db.BlockBegin)
        end = btr.openBlockEnd()
        assert isinstance(end, Db.BlockEnd)
        assert not end.objectId().isNull()
        assert isinstance(btr.openBlockEnd(Db.OpenMode.kForRead), Db.BlockEnd)

    def test_objectIds_entity_default(self):
        """Blocks only hold entities, so 0-arg and Entity-filtered results match."""
        btr = Db.BlockTableRecord(Db.curDb().modelSpaceId())
        assert btr.objectIds() == btr.objectIds(Db.Entity.desc())
        assert len(btr.objectIdArray()) == len(btr.objectIdArray(Db.Entity.desc()))

    def test_xrefDatabase_default(self, db_06457: Db.Database):
        """xrefDatabase() defaults incUnres to False."""
        btr = Db.BlockTableRecord(db_06457.modelSpaceId())
        assert isinstance(btr.xrefDatabase(), Db.Database)
        assert isinstance(btr.xrefDatabase(False), Db.Database)

    def test_postProcessAnnotativeBTR_arity(self, db_06457: Db.Database):
        """1-arg form defaults bScale to True (dispatches to the SDK, not TypeError)."""
        btr = Db.BlockTableRecord(db_06457.modelSpaceId(), Db.OpenMode.kForWrite)
        # ModelSpace is not annotative, so the SDK returns eInvalidInput;
        # a missing default would raise TypeError instead.
        with pytest.raises(RuntimeError):
            btr.postProcessAnnotativeBTR(True)
        with pytest.raises(RuntimeError):
            btr.postProcessAnnotativeBTR(True, True)
        btr.close()

    def test_addAnnoScalestoBlkRefs_default(self):
        """addAnnoScalestoBlkRefs() defaults bScale to False."""
        btr = Db.BlockTableRecord(Db.curDb().modelSpaceId(), Db.OpenMode.kForWrite)
        btr.addAnnoScalestoBlkRefs()
        btr.close()

    def test_assumeOwnershipOf_object_ids(self):
        """assumeOwnershipOf takes a collection of ObjectIds."""
        db = Db.curDb()
        model = db.modelSpace(Db.OpenMode.kForWrite)
        pt = Db.Point(Ge.Point3d(0, 0, 0))
        pid = model.appendAcDbEntity(pt)
        assert not pid.isNull()
        model.assumeOwnershipOf([pid])
        pt.close()

    def test_all_iterators(self, db_06457: Db.Database):
        model = db_06457.modelSpace()
        testids = []
        for id in model:
            testids.append(id)
        if set(testids) == set(model.objectIds()) == set(model.objectIdArray()):
            pass
        else:
            assert False

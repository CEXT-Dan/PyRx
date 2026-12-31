from __future__ import annotations

import pytest

from pyrx import Ap, Ax, Db, Ge


class TestAxView:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def _make_view(self, name: str) -> Ax.AcadView:
        return self.axDoc.views().add(name)

    # --- static / class methods ---

    def test_className(self):
        assert Ax.AcadView.className() == "AcadView"

    def test_init_raises(self):
        with pytest.raises(Exception):
            Ax.AcadView()

    def test_cast(self):
        view = self._make_view("axview_cast")
        casted = Ax.AcadView.cast(view)
        assert casted.name() == "axview_cast"

    # --- AcadObject inherited ---

    def test_isNull(self):
        view = self._make_view("axview_isnull")
        assert view.isNull() is False

    def test_objectId(self):
        view = self._make_view("axview_objectid")
        assert view.objectId().isNull() == False

    def test_objectName(self):
        view = self._make_view("axview_objectname")
        assert isinstance(view.objectName(), str)
        assert len(view.objectName()) != 0

    # --- name ---

    def test_name(self):
        view = self._make_view("axview_name")
        assert view.name() == "axview_name"

    def test_setName(self):
        view = self._make_view("axview_rename_old")
        view.setName("axview_rename_new")
        assert view.name() == "axview_rename_new"

    # --- center ---

    def test_center(self):
        view = self._make_view("axview_center")
        assert isinstance(view.center(), Ge.Point3d)

    def test_setCenter(self):
        # View.Center is a 2D coordinate (AutoCAD ActiveX remarks), despite
        # the three-element signature: put_Center rejects a 3-double
        # SAFEARRAY on AutoCAD. The getter still returns a Point3d (z == 0).
        view = self._make_view("axview_setcenter")
        view.setCenter(Ge.Point2d(1, 2))
        assert view.center() == Ge.Point3d(1, 2, 0)

    # --- height / width ---

    def test_height(self):
        view = self._make_view("axview_height")
        assert isinstance(view.height(), float)

    def test_setHeight(self):
        view = self._make_view("axview_setheight")
        view.setHeight(10.0)
        assert view.height() == 10.0

    def test_width(self):
        view = self._make_view("axview_width")
        assert isinstance(view.width(), float)

    def test_setWidth(self):
        view = self._make_view("axview_setwidth")
        view.setWidth(20.0)
        assert view.width() == 20.0

    # --- target / direction ---

    def test_target(self):
        view = self._make_view("axview_target")
        assert isinstance(view.target(), Ge.Point3d)

    def test_setTarget(self):
        view = self._make_view("axview_settarget")
        new_target = Ge.Point3d(4, 5, 6)
        view.setTarget(new_target)
        assert view.target() == new_target

    def test_direction(self):
        view = self._make_view("axview_direction")
        assert isinstance(view.direction(), Ge.Vector3d)

    def test_setDirection(self):
        view = self._make_view("axview_setdirection")
        view.setDirection(Ge.Vector3d.kZAxis)
        assert view.direction() == Ge.Vector3d.kZAxis

    # --- categoryName / layerState ---

    def test_categoryName(self):
        view = self._make_view("axview_categoryname")
        assert isinstance(view.categoryName(), str)

    def test_setCategoryName(self):
        # Re-apply the current value: inventing a category name that does
        # not exist in the drawing may be rejected by the host.
        view = self._make_view("axview_setcategoryname")
        category_name = view.categoryName()
        view.setCategoryName(category_name)
        assert view.categoryName() == category_name

    def test_layerState(self):
        view = self._make_view("axview_layerstate")
        assert isinstance(view.layerState(), str)

    def test_setLayerState(self):
        # Re-apply the current value: inventing a layer-state name that
        # does not exist in the drawing may be rejected by the host.
        view = self._make_view("axview_setlayerstate")
        layer_state = view.layerState()
        view.setLayerState(layer_state)
        assert view.layerState() == layer_state

    # --- layoutId ---

    def test_layoutId(self):
        view = self._make_view("axview_layoutid")
        assert isinstance(view.layoutId(), Db.ObjectId)

    def test_setLayoutId(self):
        view = self._make_view("axview_setlayoutid")
        layout_id = self.axDoc.layouts().item(0).objectId()
        view.setLayoutId(layout_id)
        assert view.layoutId() == layout_id

    # --- hasVpAssociation ---

    def test_hasVpAssociation(self):
        view = self._make_view("axview_hasvpassociation")
        assert isinstance(view.hasVpAssociation(), bool)

    def test_setHasVpAssociation(self):
        # The parameter is a bool (PyAcadView::setHasVpAssociation(bool)),
        # not a str as the old .pyi/DS.ARGS claimed.
        view = self._make_view("axview_sethasvpassociation")
        view.setHasVpAssociation(False)
        assert view.hasVpAssociation() == False
        view.setHasVpAssociation(True)
        assert view.hasVpAssociation() == True
        view.setHasVpAssociation(False)
        assert view.hasVpAssociation() == False

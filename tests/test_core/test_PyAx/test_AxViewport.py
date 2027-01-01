from __future__ import annotations

import pytest

from pyrx import Ap, Ax, Ge


class TestAxViewport:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def _make_viewport(self, name: str) -> Ax.AcadViewport:
        return self.axDoc.viewports().add(name)

    # --- static / class methods ---

    def test_className(self):
        assert Ax.AcadViewport.className() == "AcadViewport"

    def test_init_raises(self):
        with pytest.raises(Exception):
            Ax.AcadViewport()

    def test_cast(self):
        viewport = self._make_viewport("axviewport_cast")
        casted = Ax.AcadViewport.cast(viewport)
        assert casted.name() == "axviewport_cast"

    # --- AcadObject inherited ---

    def test_isNull(self):
        viewport = self._make_viewport("axviewport_isnull")
        assert viewport.isNull() is False

    # --- name ---

    def test_name(self):
        viewport = self._make_viewport("axviewport_name")
        assert viewport.name() == "axviewport_name"

    def test_setName(self):
        viewport = self._make_viewport("axviewport_rename_old")
        viewport.setName("axviewport_rename_new")
        assert viewport.name() == "axviewport_rename_new"

    # --- center ---

    def test_center(self):
        viewport = self._make_viewport("axviewport_center")
        assert isinstance(viewport.center(), Ge.Point3d)

    def test_setCenter(self):
        # Viewport.Center is a 2D coordinate (AutoCAD ActiveX remarks):
        # put_Center rejects a 3-double SAFEARRAY. The getter still
        # returns a Point3d (z == 0).
        viewport = self._make_viewport("axviewport_setcenter")
        viewport.setCenter(Ge.Point2d(1, 2))
        assert viewport.center() == Ge.Point3d(1, 2, 0)

    # --- height / width ---

    def test_height(self):
        viewport = self._make_viewport("axviewport_height")
        assert isinstance(viewport.height(), float)

    def test_setHeight(self):
        viewport = self._make_viewport("axviewport_setheight")
        viewport.setHeight(10.0)
        assert viewport.height() == 10.0

    def test_width(self):
        viewport = self._make_viewport("axviewport_width")
        assert isinstance(viewport.width(), float)

    def test_setWidth(self):
        viewport = self._make_viewport("axviewport_setwidth")
        viewport.setWidth(20.0)
        assert viewport.width() == 20.0

    # --- target / direction ---

    def test_target(self):
        viewport = self._make_viewport("axviewport_target")
        assert isinstance(viewport.target(), Ge.Point3d)

    def test_setTarget(self):
        viewport = self._make_viewport("axviewport_settarget")
        new_target = Ge.Point3d(4, 5, 6)
        viewport.setTarget(new_target)
        assert viewport.target() == new_target

    def test_direction(self):
        viewport = self._make_viewport("axviewport_direction")
        assert isinstance(viewport.direction(), Ge.Vector3d)

    def test_setDirection(self):
        viewport = self._make_viewport("axviewport_setdirection")
        viewport.setDirection(Ge.Vector3d.kZAxis)
        assert viewport.direction() == Ge.Vector3d.kZAxis

    # --- gridOn / orthoOn ---

    def test_gridOn(self):
        viewport = self._make_viewport("axviewport_gridon")
        assert isinstance(viewport.gridOn(), bool)

    def test_setGridOn(self):
        viewport = self._make_viewport("axviewport_setgridon")
        viewport.setGridOn(True)
        assert viewport.gridOn() == True
        viewport.setGridOn(False)
        assert viewport.gridOn() == False

    def test_orthoOn(self):
        viewport = self._make_viewport("axviewport_orthoon")
        assert isinstance(viewport.orthoOn(), bool)

    def test_setOrthoOn(self):
        viewport = self._make_viewport("axviewport_setorthoon")
        viewport.setOrthoOn(True)
        assert viewport.orthoOn() == True
        viewport.setOrthoOn(False)
        assert viewport.orthoOn() == False

    def test_orthoOn_independent_of_gridOn(self):
        # Regression test: GetOrthoOn/SetOrthoOn were copy-pastes of the
        # GridOn bodies (get_GridOn/put_GridOn), so orthoOn() returned
        # the grid flag and setOrthoOn() changed the grid flag.
        viewport = self._make_viewport("axviewport_ortho_grid_indep")
        viewport.setGridOn(True)
        viewport.setOrthoOn(False)
        assert viewport.gridOn() == True
        assert viewport.orthoOn() == False
        viewport.setGridOn(False)
        viewport.setOrthoOn(True)
        assert viewport.gridOn() == False
        assert viewport.orthoOn() == True

    # --- snap ---

    def test_snapBasePoint(self):
        viewport = self._make_viewport("axviewport_snapbasepoint")
        assert isinstance(viewport.snapBasePoint(), Ge.Point3d)

    def test_setSnapBasePoint(self):
        # SnapBasePoint is a plane coordinate: put_SnapBasePoint rejects
        # a 3-double SAFEARRAY. The getter still returns a Point3d (z == 0).
        viewport = self._make_viewport("axviewport_setsnapbasepoint")
        viewport.setSnapBasePoint(Ge.Point2d(1, 2))
        assert viewport.snapBasePoint() == Ge.Point3d(1, 2, 0)

    def test_snapOn(self):
        viewport = self._make_viewport("axviewport_snapon")
        assert isinstance(viewport.snapOn(), bool)

    def test_setSnapOn(self):
        viewport = self._make_viewport("axviewport_setsnapon")
        viewport.setSnapOn(True)
        assert viewport.snapOn() == True
        viewport.setSnapOn(False)
        assert viewport.snapOn() == False

    def test_snapRotationAngle(self):
        viewport = self._make_viewport("axviewport_snaprotationangle")
        assert isinstance(viewport.snapRotationAngle(), float)

    def test_setSnapRotationAngle(self):
        viewport = self._make_viewport("axviewport_setsnaprotationangle")
        viewport.setSnapRotationAngle(0.5)
        assert viewport.snapRotationAngle() == 0.5

    def test_snapSpacing(self):
        viewport = self._make_viewport("axviewport_snapspacing")
        assert isinstance(viewport.snapSpacing(), tuple)

    def test_setSnapSpacing(self):
        viewport = self._make_viewport("axviewport_setsnapspacing")
        viewport.setSnapSpacing(1.0, 2.0)
        assert viewport.snapSpacing() == (1.0, 2.0)

    # --- grid spacing ---

    def test_gridSpacing(self):
        viewport = self._make_viewport("axviewport_gridspacing")
        assert isinstance(viewport.gridSpacing(), tuple)

    def test_setGridSpacing(self):
        viewport = self._make_viewport("axviewport_setgridspacing")
        viewport.setGridSpacing(3.0, 4.0)
        assert viewport.gridSpacing() == (3.0, 4.0)

    # --- UCS icon ---

    def test_ucsIconOn(self):
        viewport = self._make_viewport("axviewport_ucsiconon")
        assert isinstance(viewport.ucsIconOn(), bool)

    def test_setUCSIconOn(self):
        viewport = self._make_viewport("axviewport_setucsiconon")
        viewport.setUCSIconOn(True)
        assert viewport.ucsIconOn() == True
        viewport.setUCSIconOn(False)
        assert viewport.ucsIconOn() == False

    def test_ucsIconAtOrigin(self):
        viewport = self._make_viewport("axviewport_ucsiconatorigin")
        assert isinstance(viewport.ucsIconAtOrigin(), bool)

    def test_setUCSIconAtOrigin(self):
        viewport = self._make_viewport("axviewport_setucsiconatorigin")
        viewport.setUCSIconAtOrigin(True)
        assert viewport.ucsIconAtOrigin() == True
        viewport.setUCSIconAtOrigin(False)
        assert viewport.ucsIconAtOrigin() == False

    # --- corners / arc smoothness ---

    def test_lowerLeftCorner(self):
        viewport = self._make_viewport("axviewport_lowerleftcorner")
        assert isinstance(viewport.lowerLeftCorner(), Ge.Point2d)

    def test_upperRightCorner(self):
        viewport = self._make_viewport("axviewport_upperrightcorner")
        assert isinstance(viewport.upperRightCorner(), Ge.Point2d)

    def test_arcSmoothness(self):
        viewport = self._make_viewport("axviewport_arcsmoothness")
        assert isinstance(viewport.arcSmoothness(), int)

    def test_setArcSmoothness(self):
        viewport = self._make_viewport("axviewport_setarcsmoothness")
        viewport.setArcSmoothness(10)
        assert viewport.arcSmoothness() == 10

    # --- split / setView ---

    @pytest.mark.known_failure_BRX
    def test_split(self):
        viewport = self._make_viewport("axviewport_split")
        assert viewport.split(Ax.AcViewportSplitType.acViewport2Horizontal) is None

    def test_setView(self):
        viewport = self._make_viewport("axviewport_setview")
        view = self.axDoc.views().add("axviewport_setview_view")
        assert viewport.setView(view) is None

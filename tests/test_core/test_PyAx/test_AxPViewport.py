from __future__ import annotations

import pytest

from pyrx import Ap, Ax, Ge


class TestAxPViewport:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def _add_pviewport(self) -> Ax.AcadPViewport:
        return self.axDoc.paperSpace().addPViewport(Ge.Point3d(10, 10, 0), 5.0, 5.0)

    def test_objectName(self):
        vp = self._add_pviewport()
        assert vp.objectName() == "AcDbViewport"

    def test_className(self):
        assert Ax.AcadPViewport.className() == "AcadPViewport"

    def test_init_raises(self):
        with pytest.raises(Exception):
            Ax.AcadPViewport()

    def test_cast(self):
        vp = self._add_pviewport()
        casted = Ax.AcadPViewport.cast(vp)
        assert casted is not None
        assert casted.objectName() == "AcDbViewport"

    def test_center(self):
        vp = self._add_pviewport()
        assert vp.center() == Ge.Point3d(10, 10, 0)
        vp.setCenter(Ge.Point3d(20, 20, 0))
        assert vp.center() == Ge.Point3d(20, 20, 0)

    def test_direction(self):
        vp = self._add_pviewport()
        vp.setDirection(Ge.Vector3d.kZAxis)
        assert vp.direction() == Ge.Vector3d.kZAxis

    def test_height(self):
        vp = self._add_pviewport()
        vp.setHeight(4.0)
        assert vp.height() == 4.0

    def test_width(self):
        vp = self._add_pviewport()
        vp.setWidth(3.0)
        assert vp.width() == 3.0

    def test_gridOn(self):
        vp = self._add_pviewport()
        vp.setGridOn(True)
        assert vp.gridOn() == True
        vp.setGridOn(False)
        assert vp.gridOn() == False

    def test_viewportOn(self):
        vp = self._add_pviewport()
        vp.setViewportOn(False)
        assert vp.viewportOn() == False
        vp.setViewportOn(True)
        assert vp.viewportOn() == True

    def test_displayLocked(self):
        vp = self._add_pviewport()
        vp.setDisplayLocked(True)
        assert vp.displayLocked() == True

    def test_standardScale(self):
        # Use a scale with no architectural equivalent: AutoCAD canonicalizes
        # e.g. acVp1_2 to acVp6in_1ft (the same 1:2 ratio) in this drawing.
        vp = self._add_pviewport()
        vp.setStandardScale(Ax.AcViewportScale.acVp1_100)
        assert vp.standardScale() == Ax.AcViewportScale.acVp1_100

    def test_customScale(self):
        vp = self._add_pviewport()
        vp.setCustomScale(2.5)
        assert vp.customScale() == 2.5

    def test_ucsPerViewport(self):
        vp = self._add_pviewport()
        vp.setUCSPerViewport(True)
        assert vp.ucsPerViewport() == True

    def test_snapBasePoint(self):
        vp = self._add_pviewport()
        vp.setSnapBasePoint(Ge.Point2d(1.0, 2.0))
        assert vp.snapBasePoint() == Ge.Point2d(1.0, 2.0)

    def test_snapOn(self):
        vp = self._add_pviewport()
        vp.setSnapOn(True)
        assert vp.snapOn() == True

    def test_snapRotationAngle(self):
        vp = self._add_pviewport()
        vp.setSnapRotationAngle(0.5)
        assert vp.snapRotationAngle() == 0.5

    def test_ucsIconOn(self):
        vp = self._add_pviewport()
        vp.setUCSIconOn(True)
        assert vp.ucsIconOn() == True

    def test_ucsIconAtOrigin(self):
        vp = self._add_pviewport()
        vp.setUCSIconAtOrigin(True)
        assert vp.ucsIconAtOrigin() == True

    def test_gridSpacing(self):
        vp = self._add_pviewport()
        vp.setGridSpacing(1.0, 2.0)
        assert vp.gridSpacing() == (1.0, 2.0)

    def test_snapSpacing(self):
        vp = self._add_pviewport()
        vp.setSnapSpacing(1.0, 2.0)
        assert vp.snapSpacing() == (1.0, 2.0)

    def test_display(self):
        vp = self._add_pviewport()
        assert vp.display(True) is None
        assert vp.display(False) is None

    def test_twistAngle(self):
        vp = self._add_pviewport()
        vp.setTwistAngle(0.25)
        assert vp.twistAngle() == 0.25

    def test_lensLength(self):
        vp = self._add_pviewport()
        vp.setLensLength(50.0)
        assert vp.lensLength() == 50.0

    @pytest.mark.known_failure_BRX
    def test_removeHiddenLines(self):
        vp = self._add_pviewport()
        vp.setRemoveHiddenLines(True)
        assert vp.removeHiddenLines() == True

    def test_target(self):
        vp = self._add_pviewport()
        vp.setTarget(Ge.Point3d(1, 2, 3))
        assert vp.target() == Ge.Point3d(1, 2, 3)

    def test_arcSmoothness(self):
        vp = self._add_pviewport()
        vp.setArcSmoothness(10)
        assert vp.arcSmoothness() == 10

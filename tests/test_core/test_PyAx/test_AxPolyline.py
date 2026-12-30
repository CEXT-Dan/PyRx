from __future__ import annotations

import pytest

from pyrx import Ap, Ax, Ge


class TestAxPolyline:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def test_getcoordinates(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        assert ent.objectName() == "AcDb2dPolyline"
        assert ent.coordinates() == pnts

    @pytest.mark.known_failure_IRX
    def test_setcoordinates(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        assert ent.coordinates() == pnts
        pnts.reverse()
        ent.setCoordinates(pnts)
        assert ent.coordinates() == pnts

    @pytest.mark.known_failure_IRX
    def test_getcoordinate(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        assert ent.coordinate(3) == pnts[3]

    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    def test_setcoordinate(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        ent.setCoordinate(0, Ge.Point3d(0, 1, 0))
        assert ent.coordinate(0) == Ge.Point3d(0, 1, 0)

    @pytest.mark.known_failure_IRX
    def test_closed(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        assert ent.isClosed() == False
        ent.setClosed(True)
        assert ent.isClosed() == True

    @pytest.mark.known_failure_IRX
    def test_length(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        assert ent.length() == 300.0
        ent.setClosed(True)
        assert ent.length() == 400.0

    def test_appendVertex(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        assert ent.coordinates() == pnts
        ent.appendVertex(Ge.Point3d(0, 100, 0))
        assert ent.coordinates() == pnts + [Ge.Point3d(0, 100, 0)]
        assert ent.coordinate(3) == Ge.Point3d(0, 100, 0)

    def test_getType(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        assert ent.getType() == Ax.AcPolylineType.acSimplePoly

    def test_setType(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)
        ent.setType(Ax.AcPolylineType.acFitCurvePoly)
        assert ent.getType() == Ax.AcPolylineType.acFitCurvePoly

    def test_explode(self):
        pnts = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(100, 0, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(0, 100, 0),
        ]
        axSpace = self.axDoc.modelSpace()
        ent = axSpace.addPolyline(pnts)

        entinfo = set()
        i = 0
        for ent in ent.explode():
            i += 1
            entinfo.add(ent.objectName())

        assert "AcDbLine" in entinfo
        assert i == 3

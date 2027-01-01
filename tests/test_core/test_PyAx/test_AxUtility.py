from __future__ import annotations

import math

import pytest
from pytest import approx

from pyrx import Ap, Ax, Ge


@pytest.mark.known_failure_IRX
class TestAxUtility:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def _utility(self):
        return self.axDoc.utility()

    def test_className(self):
        assert Ax.AcadUtility.className() == "AcadUtility"

    def test_angleToReal(self):
        axUt = self._utility()
        val = axUt.angleToReal("45", Ax.AcAngleUnits.acDegrees)
        assert val == approx(0.785398)
        assert axUt.angleToReal("90", Ax.AcAngleUnits.acDegrees) == approx(1.570796)
        assert axUt.angleToReal("1", Ax.AcAngleUnits.acRadians) == approx(1.0)

    def test_angleToString(self):
        axUt = self._utility()
        # BricsCAD honours precision but strips trailing zeros
        # (pi/4 -> "45" at precision 2), so use a value with
        # significant fraction digits.
        assert axUt.angleToString(0.403579, Ax.AcAngleUnits.acDegrees, 2) == "23.12"
        assert axUt.angleToString(math.pi, Ax.AcAngleUnits.acRadians, 2) == "3.14r"

    def test_distanceToReal(self):
        axUt = self._utility()
        assert axUt.distanceToReal("10", Ax.AcUnits.acDecimal) == approx(10.0)
        assert axUt.distanceToReal("2.5", Ax.AcUnits.acDecimal) == approx(2.5)

    def test_realToString(self):
        axUt = self._utility()
        # BricsCAD honours precision but strips trailing zeros
        # (10.0 -> "10" at precision 2), so use a value with
        # significant fraction digits.
        assert axUt.realToString(10.1234, Ax.AcUnits.acDecimal, 2) == "10.12"
        assert axUt.realToString(2.5, Ax.AcUnits.acDecimal, 1) == "2.5"

    def test_translateCoordinates(self):
        axUt = self._utility()
        point = Ge.Point3d(1, 2, 3)
        # 4-arg form: WCS -> WCS is the identity
        assert (
            axUt.translateCoordinates(point, Ax.AcCoordinateSystem.acWorld, Ax.AcCoordinateSystem.acWorld, 0)
            == point
        )
        # 5-arg form: same, with an OCS normal supplied
        assert (
            axUt.translateCoordinates(
                point,
                Ax.AcCoordinateSystem.acWorld,
                Ax.AcCoordinateSystem.acWorld,
                0,
                Ge.Vector3d(0, 0, 1),
            )
            == point
        )
        # 5-arg form: WCS -> OCS with a Z-axis normal is also the identity
        assert (
            axUt.translateCoordinates(
                point,
                Ax.AcCoordinateSystem.acWorld,
                Ax.AcCoordinateSystem.acOCS,
                0,
                Ge.Vector3d(0, 0, 1),
            )
            == point
        )

    def test_angleFromXAxis(self):
        axUt = self._utility()
        origin = Ge.Point3d(0, 0, 0)
        assert axUt.angleFromXAxis(origin, Ge.Point3d(1, 0, 0)) == approx(0.0)
        assert axUt.angleFromXAxis(origin, Ge.Point3d(0, 1, 0)) == approx(math.pi / 2)
        assert axUt.angleFromXAxis(origin, Ge.Point3d(-1, 0, 0)) == approx(math.pi)

    def test_polarPoint(self):
        axUt = self._utility()
        point = axUt.polarPoint(Ge.Point3d(1, 2, 3), 0.0, 5.0)
        assert point == Ge.Point3d(6, 2, 3)
        point = axUt.polarPoint(Ge.Point3d(1, 2, 3), math.pi / 2, 2.0)
        assert point.x == approx(1.0)
        assert point.y == approx(4.0)
        assert point.z == approx(3.0)

    def test_isURL(self):
        axUt = self._utility()
        assert axUt.isURL("http://example.com/file.dwg") == True
        assert axUt.isURL("https://example.com/file.dwg") == True
        assert axUt.isURL("not a url") == False
        assert axUt.isURL(r"C:\temp\file.dwg") == False

    def test_isRemoteFile(self):
        axUt = self._utility()
        flag, url = axUt.isRemoteFile(r"C:\PyRxTests\no_such_remote_file_12345.dwg")
        assert flag == False
        assert url == ""

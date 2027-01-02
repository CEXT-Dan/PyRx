from __future__ import annotations

import pytest

from pyrx import Db, Ge


class TestDbCurve:

    def test_extend_param(self):
        """Test extend method with parameter"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        arc.extend(-0.1)  # Extend beyond end

    def test_extend_point(self):
        """Test extend method with point"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        arc.extend(True, Ge.Point3d(50, -50, 0))

    def test_get_offset_curves(self):
        """Test getOffsetCurves method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getOffsetCurves(10.0)
        assert isinstance(result, list)

    def test_get_offset_curves_given_plane_normal(self):
        """Test getOffsetCurvesGivenPlaneNormal method"""
        pass  # eNotImplementedYet

    def test_get_ortho_projected_curve(self):
        """Test getOrthoProjectedCurve method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getOrthoProjectedCurve(Ge.Plane())
        assert result.isDerivedFrom(Db.Curve.desc()) == True

    def test_get_projected_curve(self):
        """Test getProjectedCurve method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getProjectedCurve(Ge.Plane(), Ge.Vector3d(0, 0, 1))
        assert isinstance(result, Db.Curve) == True

    def test_get_second_deriv(self):
        """Test getSecondDeriv method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getSecondDeriv(0.5)
        assert isinstance(result, Ge.Vector3d)

    def test_get_spline(self):
        """Test getSpline method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getSpline()
        assert isinstance(result, Db.Spline)

    def test_get_split_curves(self):
        """Test getSplitCurves method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getSplitCurves([Ge.Point3d(0, 0, 0)])
        assert isinstance(result, list)

    def test_get_split_curves_at_param(self):
        """Test getSplitCurvesAtParam method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getSplitCurvesAtParam(0.5)
        assert isinstance(result, list)

    def test_get_split_curves_at_params(self):
        """Test getSplitCurvesAtParams method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getSplitCurvesAtParams([0.2, 0.8])
        assert isinstance(result, list)

    def test_get_split_curves_at_point(self):
        """Test getSplitCurvesAtPoint method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getSplitCurvesAtPoint(Ge.Point3d(50, 50, 0))
        assert isinstance(result, list)

    def test_get_split_curves_at_points(self):
        """Test getSplitCurvesAtPoints method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getSplitCurvesAtPoints([Ge.Point3d(50, 50, 0)])
        assert isinstance(result, list)

    def test_is_on(self):
        """Test isOn method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        # test param
        result = arc.isOn(0.5)
        assert result == True
        # test point
        result = arc.isOn(Ge.Point3d(50, 50, 0))
        assert result == True

    def test_reverse_curve(self):
        """Test reverseCurve method"""
        line = Db.Line(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 0, 0))
        dir = line.direction()
        line.reverseCurve()
        assert line.direction().negate() == dir

    def test_get_param_at_dist(self):
        """Test getParamAtDist method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getParamAtDist(10.0)
        assert isinstance(result, float)

    def test_get_point_at_dist(self):
        """Test getPointAtDist method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = arc.getPointAtDist(10.0)
        assert isinstance(result, Ge.Point3d)

    def test_get_dist_at_param(self):
        """Test getDistAtParam method with proper tolerance"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        end_param = arc.getEndParam()
        distance = arc.getDistAtParam(end_param)
        expected_distance = 157.07963267948966
        assert abs(distance - expected_distance) < 1e-10

    def test_get_area(self):
        """Test getArea method with proper tolerance"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        area = arc.getArea()
        expected_area = 3926.9908169872415
        assert abs(area - expected_area) < 1e-10

    def test_get_end_param(self):
        """Test getEndParam method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        end_param = arc.getEndParam()
        assert isinstance(end_param, float)

    def test_get_start_param(self):
        """Test getStartParam method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        start_param = arc.getStartParam()
        assert isinstance(start_param, float)

    def test_get_end_point(self):
        """Test getEndPoint method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        end_point = arc.getEndPoint()
        expected_end = Ge.Point3d(100, 0, 0)
        assert expected_end == end_point

    def test_get_start_point(self):
        """Test getStartPoint method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        start_point = arc.getStartPoint()
        expected_start = Ge.Point3d(0, 0, 0)
        assert start_point == expected_start

    def test_is_closed(self):
        """Test isClosed method for an Arc (should be False)"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        assert not arc.isClosed()

    def test_get_point_at_param(self):
        """Test getPointAtParam method with proper tolerance"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        start_param = arc.getStartParam()
        end_param = arc.getEndParam()

        # Test start point
        start_point = arc.getPointAtParam(start_param)
        expected_start = Ge.Point3d(0, 0, 0)
        assert expected_start == start_point

        # Test end point
        end_point = arc.getPointAtParam(end_param)
        expected_end = Ge.Point3d(100, 0, 0)
        assert end_point == expected_end

    def test_get_param_at_point(self):
        """Test getParamAtPoint method with proper tolerance"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        start_param = arc.getStartParam()

        # Test with start point
        param_at_start = arc.getParamAtPoint(Ge.Point3d(0, 0, 0))
        assert param_at_start == start_param

    def test_get_point_at_dist_2(self):
        """Test getPointAtDist method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        end_param = arc.getEndParam()
        total_length = arc.getDistAtParam(end_param)

        # Test with half the length
        half_length = total_length / 2.0
        point_at_half = arc.getPointAtDist(half_length)
        assert isinstance(point_at_half, Ge.Point3d)

    def test_get_dist_at_point(self):
        """Test getDistAtPoint method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))

        # Test with start point
        dist_start = arc.getDistAtPoint(Ge.Point3d(100, 0, 0))
        assert abs(dist_start - 157.07963267948966) < 1e-10

    def test_get_first_deriv(self):
        """Test getFirstDeriv method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        start_param = arc.getStartParam()

        # Get derivative at start
        deriv = arc.getFirstDeriv(start_param)
        assert isinstance(deriv, Ge.Vector3d)

    def test_get_second_deriv_2(self):
        """Test getSecondDeriv method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        start_param = arc.getStartParam()

        # Get second derivative at start
        deriv = arc.getSecondDeriv(start_param)
        assert isinstance(deriv, Ge.Vector3d)

    def test_is_periodic(self):
        """Test isPeriodic method for an Arc (should be False)"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        assert not arc.isPeriodic()

    def test_get_ac_ge_curve(self):
        """Test getAcGeCurve method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))

        # Should return a curve object
        ac_ge_curve = arc.getAcGeCurve()
        assert ac_ge_curve is not None

    def test_get_closest_point_to(self):
        """Test getClosestPointTo method"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))

        # Test with a point near the curve
        test_point = Ge.Point3d(25, 25, 0)
        closest_point = arc.getClosestPointTo(test_point)
        assert isinstance(closest_point, Ge.Point3d)

    def test_get_closest_point_to_extend(self):
        """Test getClosestPointTo(point, extend) overload: second argument is bool, not direction"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))

        # Without extension, a point beyond the end clamps to the end point
        closest = arc.getClosestPointTo(Ge.Point3d(150, 0, 0), False)
        assert closest == Ge.Point3d(100, 0, 0)

        # With extension, still returns a point on the (extended) curve
        closest_ext = arc.getClosestPointTo(Ge.Point3d(150, 0, 0), True)
        assert isinstance(closest_ext, Ge.Point3d)

        # Point near the curve with extend=False lies on the curve
        closest = arc.getClosestPointTo(Ge.Point3d(25, 25, 0), False)
        assert arc.isOn(closest) == True

    def test_get_closest_point_to_direction(self):
        """Test getClosestPointTo(point, direction, extend) overload"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))

        # Projecting along Z, a point above the plane finds the same
        # closest point as the in-plane point
        closest = arc.getClosestPointTo(Ge.Point3d(25, 25, 10), Ge.Vector3d(0, 0, 1), False)
        assert isinstance(closest, Ge.Point3d)
        assert abs(closest.z) < 1e-9
        assert arc.isOn(closest) == True
        in_plane = arc.getClosestPointTo(Ge.Point3d(25, 25, 0))
        assert closest.distanceTo(in_plane) < 1e-6

    @pytest.mark.known_failure_ZRX  # createFromAcGeCurve throws PyNotimplementedByHost on ZRX
    def test_create_from_ac_ge_curve(self):
        """Test createFromAcGeCurve(geCurve) overload: normal is omitted (SDK computes it)"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = Db.Curve.createFromAcGeCurve(arc.getAcGeCurve())
        assert isinstance(result, Db.Curve)
        assert result.getStartPoint() == Ge.Point3d(0, 0, 0)
        assert result.getEndPoint() == Ge.Point3d(100, 0, 0)

    @pytest.mark.known_failure_ZRX  # createFromAcGeCurve throws PyNotimplementedByHost on ZRX
    def test_create_from_ac_ge_curve_with_normal(self):
        """Test createFromAcGeCurve(geCurve, normal) overload"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = Db.Curve.createFromAcGeCurve(arc.getAcGeCurve(), Ge.Vector3d.kZAxis)
        assert isinstance(result, Db.Curve)
        # This arc runs clockwise viewed from +Z; supplying +Z as normal
        # reverses its parameterization (geometry and midpoint unchanged).
        assert result.getStartPoint() == Ge.Point3d(100, 0, 0)
        assert result.getEndPoint() == Ge.Point3d(0, 0, 0)
        mid = result.getPointAtParam((result.getStartParam() + result.getEndParam()) / 2.0)
        assert mid == Ge.Point3d(50, 50, 0)

    @pytest.mark.known_failure_ZRX  # createFromAcGeCurve throws PyNotimplementedByHost on ZRX
    def test_create_from_ac_ge_curve_with_normal_and_tol(self):
        """Test createFromAcGeCurve(geCurve, normal, tol) overload"""
        arc = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        result = Db.Curve.createFromAcGeCurve(arc.getAcGeCurve(), Ge.Vector3d.kZAxis, Ge.Tol())
        assert isinstance(result, Db.Curve)
        # Same +Z-normal reversal as test_create_from_ac_ge_curve_with_normal.
        assert result.getStartPoint() == Ge.Point3d(100, 0, 0)
        assert result.getEndPoint() == Ge.Point3d(0, 0, 0)
        mid = result.getPointAtParam((result.getStartParam() + result.getEndParam()) / 2.0)
        assert mid == Ge.Point3d(50, 50, 0)

    def test_set_from_ac_ge_curve(self):
        """Test setFromAcGeCurve(geCurve) overload: normal is omitted (SDK computes it)"""
        source = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        target = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(10, 10, 0), Ge.Point3d(20, 0, 0))
        target.setFromAcGeCurve(source.getAcGeCurve())
        assert target.getStartPoint() == Ge.Point3d(0, 0, 0)
        assert target.getEndPoint() == Ge.Point3d(100, 0, 0)

    def test_set_from_ac_ge_curve_with_normal(self):
        """Test setFromAcGeCurve(geCurve, normal) overload"""
        source = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        target = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(10, 10, 0), Ge.Point3d(20, 0, 0))
        target.setFromAcGeCurve(source.getAcGeCurve(), Ge.Vector3d.kZAxis)
        # Same +Z-normal reversal as test_create_from_ac_ge_curve_with_normal.
        assert target.getStartPoint() == Ge.Point3d(100, 0, 0)
        assert target.getEndPoint() == Ge.Point3d(0, 0, 0)
        mid = target.getPointAtParam((target.getStartParam() + target.getEndParam()) / 2.0)
        assert mid == Ge.Point3d(50, 50, 0)

    def test_set_from_ac_ge_curve_with_normal_and_tol(self):
        """Test setFromAcGeCurve(geCurve, normal, tol) overload"""
        source = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(50, 50, 0), Ge.Point3d(100, 0, 0))
        target = Db.Arc(Ge.Point3d(0, 0, 0), Ge.Point3d(10, 10, 0), Ge.Point3d(20, 0, 0))
        target.setFromAcGeCurve(source.getAcGeCurve(), Ge.Vector3d.kZAxis, Ge.Tol())
        # Same +Z-normal reversal as test_create_from_ac_ge_curve_with_normal.
        assert target.getStartPoint() == Ge.Point3d(100, 0, 0)
        assert target.getEndPoint() == Ge.Point3d(0, 0, 0)
        mid = target.getPointAtParam((target.getStartParam() + target.getEndParam()) / 2.0)
        assert mid == Ge.Point3d(50, 50, 0)

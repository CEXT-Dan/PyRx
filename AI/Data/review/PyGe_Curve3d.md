---
module: PyGe
class: Curve3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:1156
binding: PyRxCore/PyGeCurve3d.cpp:21
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeCurve3d.cpp:270-275 vs PyRxCore/PyGeCurve3d.h:46 (SDK: M:\Dev\ArxSdk\ARX2028\inc\gecurv3d.h:102-106)
  Evidence: `getProjClosestPointsTo2` calls `impObj()->getProjClosestPointTo(*curve3d.impObj(), projectDirection, curvea, curveb)` without the `tol` argument, then returns `make_tuple(PyGePointOnCurve3d(curvea), PyGePointOnCurve3d(curveb), tol)` — a 3-tuple whose third element is the input tolerance. The binding at PyRxCore/PyGeCurve3d.cpp:47 and the pyi at pyrx/PyGe.pyi:1269-1271 declare a `tol` parameter and a 2-tuple return; the SDK overload takes `const AcGeTol& tol` and has no tolerance out-parameter.
  Proposed fix: Pass `tol` as the final argument to the SDK call and return only the two `PyGePointOnCurve3d` values, as `getProjClosestPointsTo1` does at PyRxCore/PyGeCurve3d.cpp:262-267.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGeCurve3d.cpp:80 vs PyRxCore/PyGeCurve3d.h:79 (SDK: M:\Dev\ArxSdk\ARX2028\inc\gecurv3d.h:176-178)
  Evidence: The `area` binding's `DS.ARGS` and the pyi at pyrx/PyGe.pyi:1163 declare `tol: float`, but the wrapper signature `area2` takes `const AcGeTol& tol` and the SDK `area(double, double, double&, const AcGeTol&)` also takes an `AcGeTol`. (Contrast `length`/`paramAtLength`, whose SDK tolerance is a plain `double`.)
  Proposed fix: Change the pyi and `DS.ARGS` tolerance type to `PyGe.Tol`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1188-1190 vs PyRxCore/PyGeCurve3d.cpp:32-35 (wrapper bodies PyRxCore/PyGeCurve3d.cpp:176-190)
  Evidence: The pyi declares a single `closestPointTo(other: Point3d | Curve3d, tol=...) -> Point3d`, but the curve overloads `closestPointTo3`/`closestPointTo4` return `boost::python::make_tuple(pnt, pntOnOtherCrv)` — a 2-tuple of `Point3d` — while only the point overloads return a single `Point3d`.
  Proposed fix: Split the pyi into `@overload`s: point input returns `Point3d`; curve input returns `tuple[Point3d, Point3d]`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1228-1230 vs PyRxCore/PyGeCurve3d.cpp:38-39 (wrapper bodies PyRxCore/PyGeCurve3d.cpp:206-220)
  Evidence: The pyi declares `getClosestPointsTo(...) -> tuple[PyGe.Point3d, PyGe.Point3d]`, but `getClosestPointsTo1`/`getClosestPointsTo2` return `make_tuple(PyGePointOnCurve3d(curvea), PyGePointOnCurve3d(curveb))`.
  Proposed fix: Change the pyi return to `tuple[PyGe.PointOnCurve3d, PyGe.PointOnCurve3d]`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1202 vs PyRxCore/PyGeCurve3d.cpp:88-89 (wrapper body PyRxCore/PyGeCurve3d.cpp:591-599)
  Evidence: The pyi declares `evalPoint(param, numDeriv=1) -> Point3d`, but `evalPoint2` returns `make_tuple(pnt, vecs)` — a 2-tuple of the point and a list of derivative vectors — while only `evalPoint1` returns a bare `Point3d`.
  Proposed fix: Split the pyi into `@overload`s: `evalPoint(param) -> Point3d` and `evalPoint(param, numDeriv) -> tuple[Point3d, list[PyGe.Vector3d]]`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1469-1472 vs PyRxCore/PyGeCurve3d.cpp:26-27 (wrapper body PyRxCore/PyGeCurve3d.cpp:141-144; SDK: M:\Dev\ArxSdk\ARX2028\inc\gecurv3d.h:55-56)
  Evidence: The pyi declares `setInterval(val: Interval = ...) -> None`, but `setInterval2` returns `bool` from the SDK `setInterval(const AcGeInterval&)` which returns `Adesk::Boolean`; only the no-argument `setInterval1` returns `void`.
  Proposed fix: Split the pyi into `@overload`s: no-argument form returns `None`; interval form returns `bool`.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1379 vs PyRxCore/PyGeCurve3d.cpp:58-61 (wrapper bodies PyRxCore/PyGeCurve3d.cpp:351-377)
  Evidence: The pyi declares a single `isOn(val: float | Point3d, tol=...) -> tuple`, but the point overloads `isOn1`/`isOn2` return a 2-tuple `(bool, param)` while the double overloads `isOn3`/`isOn4` return a 1-tuple `(bool,)`.
  Proposed fix: Split the pyi into `@overload`s with the correct return arity for each input type.

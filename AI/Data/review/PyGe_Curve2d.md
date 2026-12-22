---
module: PyGe
class: Curve2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:1099
binding: PyRxCore/PyGeCurve2d.cpp:17
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1106 vs PyRxCore/PyGeCurve2d.h:56 and M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:124-126
  Evidence: pyi says `area(self, startParam: float, endParam: float, tol: float = ..., /) -> float`, and the `DS.ARGS` at PyRxCore/PyGeCurve2d.cpp:56 also says `tol : float = ...`, while the wrapper `area2` at PyRxCore/PyGeCurve2d.cpp:338-342 takes `const AcGeTol& tol` (declared PyRxCore/PyGeCurve2d.h:56) and forwards it to the SDK `area(double, double, double&, const AcGeTol& tol = AcGeContext::gTol)` at M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:124-126. A `float` argument as the pyi shows does not bind to the `AcGeTol` overload.
  Proposed fix: Change the pyi `tol` type to `PyGe.Tol` and the `DS.ARGS` at PyRxCore/PyGeCurve2d.cpp:56 to `"tol : PyGe.Tol = ..."`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1112-1114 vs PyRxCore/PyGeCurve2d.cpp:156-170 and PyRxCore/PyGeCurve2d.h:30-31
  Evidence: pyi declares a single signature `closestPointTo(self, other: PyGe.Point2d | PyGe.Curve2d, tol: PyGe.Tol = ..., /) -> Point2d`, while the curve overloads `closestPointTo3`/`closestPointTo4` return `boost::python::tuple` via `make_tuple(pnt, pntOnOtherCrv)` (PyRxCore/PyGeCurve2d.cpp:156-170, declared PyRxCore/PyGeCurve2d.h:30-31), matching the SDK `closestPointTo(const AcGeCurve2d&, AcGePoint2d& pntOnOtherCrv, const AcGeTol&)` at M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:65-67. Only the `Point2d` overloads return a bare `Point2d` (PyRxCore/PyGeCurve2d.cpp:146-154).
  Proposed fix: Split the pyi into `@overload`s: `Point2d` input -> `Point2d`; `Curve2d` input -> `tuple[PyGe.Point2d, PyGe.Point2d]`, both with `tol: PyGe.Tol = ...`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1121-1123 vs PyRxCore/PyGeCurve2d.cpp:186-200 and M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:76-79
  Evidence: pyi says `getClosestPointsTo(self, other: PyGe.Curve2d, tol: PyGe.Tol = ..., /) -> tuple[PyGe.Point3d, PyGe.Point3d]`, while both wrapper bodies return `make_tuple(PyGePointOnCurve2d(curvea), PyGePointOnCurve2d(curveb))` (PyRxCore/PyGeCurve2d.cpp:186-200, declared PyRxCore/PyGeCurve2d.h:34-35) from the SDK `getClosestPointTo(const AcGeCurve2d&, AcGePointOnCurve2d&, AcGePointOnCurve2d&)` at M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:76-79. The `Point3d` return type is a 3d copy-paste.
  Proposed fix: Change the pyi return type to `tuple[PyGe.PointOnCurve2d, PyGe.PointOnCurve2d]`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1118 vs PyRxCore/PyGeCurve2d.cpp:459-468 and PyRxCore/PyGeCurve2d.h:68
  Evidence: pyi declares a single signature `evalPoint(self, param: float, numDeriv: int = 1, /) -> Point2d`, while `evalPoint2` returns `make_tuple(pnt, vecs)`, a tuple of the point and a list of `AcGeVector2d` derivatives (PyRxCore/PyGeCurve2d.cpp:459-468, declared PyRxCore/PyGeCurve2d.h:68), matching the SDK `evalPoint(double param, int numDeriv, AcGeVector2dArray& derivArray)` at M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:177-178. Only `evalPoint1` returns a bare `Point2d` (PyRxCore/PyGeCurve2d.cpp:454-457).
  Proposed fix: Split the pyi into `@overload`s: `evalPoint(param) -> Point2d`; `evalPoint(param, numDeriv: int = 1) -> tuple[PyGe.Point2d, list[PyGe.Vector2d]]`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1154 vs PyRxCore/PyGeCurve2d.cpp:121-124 and PyRxCore/PyGeCurve2d.h:23
  Evidence: pyi declares a single signature `setInterval(self, val: PyGe.Interval = ..., /) -> None`, collapsing the no-argument `setInterval1` (void, PyRxCore/PyGeCurve2d.cpp:116-119) with `setInterval2`, which returns `Adesk::Boolean` from the SDK `setInterval(const AcGeInterval& intrvl)` (PyRxCore/PyGeCurve2d.cpp:121-124, declared PyRxCore/PyGeCurve2d.h:23, SDK M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:51). Calling `setInterval(interval)` returns a boolean, not `None`.
  Proposed fix: Split the pyi into `@overload`s: `setInterval(self, /) -> None` and `setInterval(self, val: PyGe.Interval, /) -> bool`.
- [WARNING] OVERLOAD — pyrx/PyGe.pyi:1145 vs PyRxCore/PyGeCurve2d.cpp:218-242 and PyRxCore/PyGeCurve2d.h:38-41
  Evidence: pyi declares a single signature `isOn(self, pt: float | PyGe.Point2d, tol: PyGe.Tol = ..., /) -> tuple:` with an unspecified element type, while the `Point2d` overloads return a 2-tuple `(bool, param: double)` (PyRxCore/PyGeCurve2d.cpp:218-232) and the `double param` overloads return a 1-tuple `(bool,)` (PyRxCore/PyGeCurve2d.cpp:234-242), matching the distinct SDK overloads at M:\Dev\ArxSdk\ARX2027\inc\gecurv2d.h:91-96. The bare `-> tuple` hides both the arity difference and the output parameter.
  Proposed fix: Split the pyi into `@overload`s: `isOn(self, pnt: PyGe.Point2d, tol: PyGe.Tol = ..., /) -> tuple[bool, float]` and `isOn(self, param: float, tol: PyGe.Tol = ..., /) -> tuple[bool]`.

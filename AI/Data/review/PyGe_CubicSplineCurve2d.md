---
module: PyGe
class: CubicSplineCurve2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:983
binding: PyRxCore/PyGeSplineEnt2d.cpp:167
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyGeSplineEnt2d.cpp:164 (binding side) vs PyRxCore/PyGeSplineEnt2d.cpp:206-207 (C++/SDK side)
  Evidence: The `DS.CTOR` doc string at PyRxCore/PyGeSplineEnt2d.cpp:164 and the generated `.pyi` overload at pyrx/PyGe.pyi:1011-1022 both declare `firstDerivs: list[PyGe.Point2d]`, but the wrapper constructor at PyRxCore/PyGeSplineEnt2d.cpp:206-207 converts `firstDerivs` with `PyListToVector2dArray` (PyRxCore/PyConverter.cpp:232-243, expecting `AcGeVector2d`), matching the SDK `AcGeCubicSplineCurve2d(const AcGeKnotVector&, const AcGePoint2dArray&, const AcGeVector2dArray&, ...)` at M:\Dev\ArxSdk\ARX2027\inc\gecspl2d.h:61-64. A caller following the stub passes `Point2d` objects, which the `Vector2d` converter rejects.
  Proposed fix: Change `firstDerivs: list[PyGe.Point2d]` to `list[PyGe.Vector2d]` in the `DS.CTOR` string at PyRxCore/PyGeSplineEnt2d.cpp:164, then regenerate `pyrx/PyGe.pyi` (cf. the 3d sibling, PyRxCore/PyGeSplineEnt3d.cpp:176).
- [WARNING] DEFAULT — PyRxCore/PyGeSplineEnt2d.cpp:169-172 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gecspl2d.h:44-64 (C++/SDK side)
  Evidence: All four `init<>` overloads require every trailing parameter, and the `.pyi` mirrors this (pyrx/PyGe.pyi:990, 995, 1000-1007, 1011-1022), but the SDK defaults `tol = AcGeContext::gTol` (gecspl2d.h:44-45, 49-52), `epsilon = AcGeContext::gTol.equalPoint()` (gecspl2d.h:56-57), and `isPeriodic = Adesk::kFalse` (gecspl2d.h:61-64). No shorter overload (e.g. `(curve)`, `(fitPnts)`, `(fitPnts, startDeriv, endDeriv)`, `(knots, fitPnts, firstDerivs)`) is bound, so the SDK defaults are unreachable from Python.
  Proposed fix: Add the shorter `init<>` overloads (or `arg()` defaults on the existing `init<>`s) forwarding the SDK defaults, then regenerate `pyrx/PyGe.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyGeSplineEnt2d.cpp:167 (binding side) vs AI/Data/classes_without_tests.json:1934-1937 (C++/SDK side)
  Evidence: `CubicSplineCurve2d` is listed in `AI/Data/classes_without_tests.json` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. No CAD test exercises the constructors or the `firstDerivs` conversion.
  Proposed fix: Add a CAD test covering all five constructors (including a `list[PyGe.Vector2d]` `firstDerivs` call) and the `fitPointAt`/`firstDerivAt` accessors.

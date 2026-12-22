---
module: PyGe
class: CurveCurveInt3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:1619
binding: PyRxCore/PyGeCurveCurveInt3d.cpp:22
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:1702-1711 (binding side) vs PyRxCore/PyGeCurveCurveInt3d.cpp:27 (C++/SDK side)
  Evidence: pyi says `__init__(self, curve1: PyGe.Curve3d, curve2: PyGe.Curve3d, range1: PyGe.Interval, range2: PyGe.Interval, tol: PyGe.Tol, /)` at pyrx/PyGe.pyi:1702-1711, and the `DS.CTOR` doc string lists the same 5-argument form at PyRxCore/PyGeCurveCurveInt3d.cpp:19. The binding binds the 6-argument `init<const PyGeCurve3d&, const PyGeCurve3d&, const PyGeInterval&, const PyGeInterval&, const AcGeVector3d&, const AcGeTol&>` at PyRxCore/PyGeCurveCurveInt3d.cpp:27, matching the wrapper declaration at PyRxCore/PyGeCurveCurveInt3d.h:22 and its body at PyRxCore/PyGeCurveCurveInt3d.cpp:77-79, which forwards `(range1.imp, range2.imp, planeNormal, tol)` to the SDK `AcGeCurveCurveInt3d(const AcGeCurve3d&, const AcGeCurve3d&, const AcGeInterval&, const AcGeInterval&, const AcGeVector3d&, const AcGeTol&)` at M:\Dev\ArxSdk\ARX2027\inc\gecint3d.h:39-42. A call per the stub drops `planeNormal` and shifts `tol` into its position, so it matches no `init<>` overload at runtime.
  Proposed fix: Change the pyi overload at pyrx/PyGe.pyi:1702-1711 and the `DS.CTOR` entry at PyRxCore/PyGeCurveCurveInt3d.cpp:19 to `curve1, curve2, range1, range2, planeNormal: PyGe.Vector3d, tol: PyGe.Tol`, then regenerate the pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyGeCurveCurveInt3d.cpp:48 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gecint3d.h:84-95 (C++/SDK side)
  Evidence: The chain binds only the 2-argument `set` via `PyGeCurveCurveInt3d::set1` at PyRxCore/PyGeCurveCurveInt3d.cpp:48 (declared at PyRxCore/PyGeCurveCurveInt3d.h:47, implemented at PyRxCore/PyGeCurveCurveInt3d.cpp:212-215, which forwards only `*curve1.impObj(), *curve2.impObj()`), and pyrx/PyGe.pyi:1770 likewise exposes only `set(self, c1, c2)`. The SDK declares two `set` overloads, `set(const AcGeCurve3d&, const AcGeCurve3d&, const AcGeVector3d& = AcGeVector3d::kIdentity, const AcGeTol& = AcGeContext::gTol)` and `set(const AcGeCurve3d&, const AcGeCurve3d&, const AcGeInterval&, const AcGeInterval&, const AcGeVector3d& = AcGeVector3d::kIdentity, const AcGeTol& = AcGeContext::gTol)` at M:\Dev\ArxSdk\ARX2027\inc\gecint3d.h:84-95, so custom `planeNormal`/`tol` and range-limited `set` calls are unreachable from Python.
  Proposed fix: Add `set` wrappers forwarding `planeNormal`/`tol` and `range1.imp`/`range2.imp`/`planeNormal`/`tol` to `impObj()->set(...)`, bind them as `.def("set", ...)` overloads alongside PyRxCore/PyGeCurveCurveInt3d.cpp:48, and add matching `@overload def set(...) -> None` entries to pyrx/PyGe.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGeCurveCurveInt3d.cpp:22 (binding side) vs AI/Data/classes_without_tests.json:1946-1949 (C++/SDK side)
  Evidence: `CurveCurveInt3d` is listed in AI/Data/classes_without_tests.json:1946-1949 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test covering all five constructors, the query methods, `changeCurveOrder`/`orderWrt1`/`orderWrt2`, and `set` once its overloads are bound.

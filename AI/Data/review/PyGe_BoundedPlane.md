---
module: PyGe
class: BoundedPlane
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:351
binding: PyRxCore/PyGePlane.cpp:261
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePlane.cpp:275 vs PyRxCore/PyGePlane.cpp:397-400
  Evidence: `.def("copycast", &PyGeBoundedPlane::cast, ...)` binds `cast`, not `copycast`. C++ `copycast()` (PyRxCore/PyGePlane.cpp:397-400, declared PyRxCore/PyGePlane.h:64) returns `PyGeBoundedPlane(static_cast<AcGeBoundedPlane*>(src.impObj()->copy()))`, while `cast()` (PyRxCore/PyGePlane.cpp:392-395) uses `PyGeEntity3dCast`, which swaps the `shared_ptr` (PyRxCore/PyGeEntity3d.h:47-54), aliasing the source instead of copying it. `pyrx/PyGe.pyi:380` declares `copycast` separately from `cast` (pyrx/PyGe.pyi:376).
  Proposed fix: Bind `&PyGeBoundedPlane::copycast` at PyRxCore/PyGePlane.cpp:275.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:381-383 vs PyRxCore/PyGePlane.cpp:310-316
  Evidence: The single `.pyi` `intersectWith(val: LinearEnt3d | Plane | BoundedPlane, tol=...) -> tuple[bool, PyGe.LineSeg3d]` collapses all six `.def` overloads (PyRxCore/PyGePlane.cpp:265-270) into one signature. For `LinearEnt3d`, `intersectWith1`/`intersectWith2` (PyRxCore/PyGePlane.cpp:310-324) return `tuple(bool, AcGePoint3d)`, matching the SDK `M:\Dev\ArxSdk\ARX2026\inc\gebndpln.h:43-44` (`AcGePoint3d&` out-param); only the `Plane`/`BoundedPlane` overloads return `LineSeg3d` (PyRxCore/PyGePlane.cpp:326-372, `gebndpln.h:45-48`).
  Proposed fix: Split the `.pyi` into `@overload`s: `LinearEnt3d -> tuple[bool, PyGe.Point3d]` and `Plane | BoundedPlane -> tuple[bool, PyGe.LineSeg3d]`, each with optional `tol`.
- [INFO] WRAPPER_BODY — PyRxCore/PyGePlane.cpp:238 vs PyRxCore/PyGePlane.cpp:222-229
  Evidence: `PyGeBoundedPlanePickleSuite::setstate` raises `"Invalid pickle state for AcGePlane."`, copied from `PyGePlanePickleSuite` (PyRxCore/PyGePlane.cpp:25); the suite handles `PyGeBoundedPlane`/`AcGeBoundedPlane`.
  Proposed fix: Change the message at PyRxCore/PyGePlane.cpp:238 to `AcGeBoundedPlane`.
- [INFO] TEST_GAP — PyRxCore/PyGePlane.cpp:261 vs AI/Data/classes_without_tests.json:1914-1917
  Evidence: `BoundedPlane` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `copycast` independence and the distinct `intersectWith` return types.

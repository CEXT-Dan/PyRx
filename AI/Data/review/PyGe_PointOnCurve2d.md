---
module: PyGe
class: PointOnCurve2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3829
binding: PyRxCore/PyGePointEnt2d.cpp:73
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGePointEnt2d.cpp:87 (binding side) vs PyRxCore/PyGePointEnt2d.h:57 (C++/SDK side)
  Evidence: pyrx/PyGe.pyi:3860 says `cast(otherObject: PyGe.Entity2d) -> PointEnt2d` and PyRxCore/PyGePointEnt2d.cpp:87 binds `.def("cast", &PyGePointOnCurve2d::cast, ...)`, but `PyGePointOnCurve2d` declares no own `cast` — only `static PyGePointOnCurve2d copy(const PyGeEntity2d& src)` at PyRxCore/PyGePointEnt2d.h:57, implemented at PyRxCore/PyGePointEnt2d.cpp:225-228 via `PyGeEntity2dCast<PyGePointOnCurve2d, AcGePointOnCurve2d>`. Unqualified lookup therefore resolves to the inherited `PyGePointEnt2d::cast` (PyRxCore/PyGePointEnt2d.h:17, PyRxCore/PyGePointEnt2d.cpp:30-33), which returns `PyGePointEnt2d`; the typed helper is never bound. The 3d sibling declares its own `cast` at PyRxCore/PyGePointEnt3d.h:57 and binds it. `.pyi` == `.def` here because both reproduce the wrong binding.
  Proposed fix: Rename `copy` to `cast` in PyRxCore/PyGePointEnt2d.h:57 and PyRxCore/PyGePointEnt2d.cpp:225 (keeping the body), so PyRxCore/PyGePointEnt2d.cpp:87 binds the own typed `cast`; regenerate pyrx/PyGe.pyi:3860 to return `PointOnCurve2d`.
- [WARNING] MISSING_BINDING — PyRxCore/PyGePointEnt2d.cpp:73-90 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\geponc2d.h:58-61 (C++/SDK side)
  Evidence: The `class_<PyGePointOnCurve2d>` chain at PyRxCore/PyGePointEnt2d.cpp:73-90 and pyrx/PyGe.pyi:3829-3884 have no `isSingular` or `curvature` bindings, although the SDK declares `isSingular(const AcGeTol& tol = AcGeContext::gTol) const` and `curvature(double& res)` / `curvature(double param, double& res)`. Wrapper declarations exist but are disabled under `#ifdef NEVER //acad link error` at PyRxCore/PyGePointEnt2d.h:45-53 and PyRxCore/PyGePointEnt2d.cpp:169-213, so the gap is a known disabled feature rather than an accidental omission; the 3d sibling binds both methods.
  Proposed fix: Resolve the link error, enable the disabled wrappers, bind `isSingular` and both `curvature` overloads (mirroring the PointOnCurve3d approach), and add matching entries to pyrx/PyGe.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGePointEnt2d.cpp:73 (binding side) vs AI/Data/classes_without_tests.json:2050-2053 (C++/SDK side)
  Evidence: `PyGe.PointOnCurve2d` is listed in AI/Data/classes_without_tests.json:2050-2053 (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test class for `PyGe.PointOnCurve2d` covering the constructors, `curve`/`parameter`/`point`/`deriv` overloads, `setCurve`/`setParameter`, and `cast`/`copycast`/`className`.

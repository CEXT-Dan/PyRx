---
module: PyGe
class: LinearEnt3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2745
binding: PyRxCore/PyGeLinearEnt3d.cpp:32
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeLinearEnt3d.cpp:258-261 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\gelent3d.h:30 (C++/SDK side)
  Evidence: `PyGeLinearEnt3d::className()` returns `"AcGeLinearEnt2d"` at PyRxCore/PyGeLinearEnt3d.cpp:260, but this wrapper is for `AcGeLinearEnt3d` (SDK class at M:\Dev\ArxSdk\ARX2028\inc\gelent3d.h:30, declared in PyRxCore/PyGeLinearEnt3d.h:47). The returned string is copied from `PyGeLinearEnt2d::className()` at PyRxCore/PyGeLinearEnt2d.cpp:132-134, where it is correct; the sibling `PyGeLine3d::className()` at PyRxCore/PyGeLinearEnt3d.cpp:382-385 correctly returns `"AcGeLine3d"`.
  Proposed fix: Change the return at PyRxCore/PyGeLinearEnt3d.cpp:260 to `"AcGeLinearEnt3d"`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:2769-2776 (binding side) vs PyRxCore/PyGeLinearEnt3d.cpp:43-46 (C++/SDK side)
  Evidence: The pyi declares all six `isOn` overloads as `-> tuple[bool, float]`, but only `isOn1`/`isOn2` (point input) return `make_tuple(res, param)` at PyRxCore/PyGeLinearEnt3d.cpp:138-152. `isOn3`/`isOn4` (double param) and `isOn5`/`isOn6` (plane) return a bare `Adesk::Boolean` at PyRxCore/PyGeLinearEnt3d.cpp:154-172, matching the header at PyRxCore/PyGeLinearEnt3d.h:27-30 and the SDK overloads `isOn(double, ...)` / `isOn(const AcGePlane&, ...)` at M:\Dev\ArxSdk\ARX2028\inc\gelent3d.h:61-64, which have no output parameter.
  Proposed fix: Split the pyi: `isOn(pnt: Point3d, tol=...) -> tuple[bool, float]` for the point overloads, and `isOn(param: float, tol=...) -> bool` / `isOn(plane: Plane, tol=...) -> bool` for the param/plane overloads.
- [INFO] TEST_GAP — PyRxCore/PyGeLinearEnt3d.cpp:32 (binding side) vs AI/Data/classes_without_tests.json:2002-2005 (C++/SDK side)
  Evidence: `LinearEnt3d` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the `intersectWith`/`projIntersectWith`/`overlap` tuple returns, the distinct `isOn` return shapes, and `className()`.

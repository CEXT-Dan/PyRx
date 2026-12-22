---
module: PyGe
class: CurveCurveInt2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:1474
binding: PyRxCore/PyGeCurveCurveInt2d.cpp:23
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGeCurveCurveInt2d.cpp:23-51 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gecint2d.h:81-88 (C++/SDK side)
  Evidence: The `class_<PyGeCurveCurveInt2d>` chain at PyRxCore/PyGeCurveCurveInt2d.cpp:23-51 and the wrapper declaration at PyRxCore/PyGeCurveCurveInt2d.h:29-53 bind every other SDK query/mutator (`curve1`/`curve2`, `getIntRanges`, `tolerance`, `numIntPoints`, `intPoint`, `getIntParams`, `getPointOnCurve1`/`getPointOnCurve2`, `getIntConfigs`, `isTangential`/`isTransversal`, `intPointTol`, `overlapCount`/`overlapDirection`, `getOverlapRanges`, `changeCurveOrder`, `orderWrt1`/`orderWrt2`) but have no `set` wrapper or `.def("set", ...)`, and pyrx/PyGe.pyi:1593-1617 likewise has no `set`. The SDK declares two `set` overloads, `set(const AcGeCurve2d&, const AcGeCurve2d&, const AcGeTol& = AcGeContext::gTol)` and `set(const AcGeCurve2d&, const AcGeCurve2d&, const AcGeInterval&, const AcGeInterval&, const AcGeTol& = AcGeContext::gTol)` at M:\Dev\ArxSdk\ARX2027\inc\gecint2d.h:81-88; the 3d sibling binds its equivalent at PyRxCore/PyGeCurveCurveInt3d.cpp:48.
  Proposed fix: Add `PyGeCurveCurveInt2d::set` wrapper(s) forwarding `*curve1.impObj()`, `*curve2.impObj()`, `range1.imp`/`range2.imp` and `tol` to `impObj()->set(...)`, bind them as `.def("set", ...)` overloads (mirroring the constructor split of the default `tol`), and add matching `@overload def set(...) -> None` entries to pyrx/PyGe.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGeCurveCurveInt2d.cpp:23 (binding side) vs AI/Data/classes_without_tests.json:1942-1945 (C++/SDK side)
  Evidence: `PyGe.CurveCurveInt2d` is listed in AI/Data/classes_without_tests.json:1942-1945 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test class for `PyGe.CurveCurveInt2d` covering all five constructors, all query methods, `changeCurveOrder`/`orderWrt1`/`orderWrt2`, and `set` once bound.

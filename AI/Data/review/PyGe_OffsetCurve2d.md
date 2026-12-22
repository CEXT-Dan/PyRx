---
module: PyGe
class: OffsetCurve2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3377
binding: PyRxCore/PyGeCurve2d.cpp:1202
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGeCurve2d.cpp:1202-1207 and pyrx/PyGe.pyi:3377-3385 vs M:\Dev\ArxSdk\ARX2027\inc\geoffc2d.h:35-43
  Evidence: The `class_<PyGeOffsetCurve2d>` chain at PyRxCore/PyGeCurve2d.cpp:1202-1207 binds only the constructor, `cast`, `copycast`, and `className`, and pyrx/PyGe.pyi:3377-3385 likewise exposes only those (plus inherited members). The SDK declares six further methods with no wrapper in PyRxCore/PyGeCurve2d.h:189-201 or `.def` in the chain: `curve() const`, `offsetDistance() const`, `paramDirection() const`, and `transformation() const` at geoffc2d.h:35-38, and `setCurve(const AcGeCurve2d&)` / `setOffsetDistance(double)` at geoffc2d.h:42-43. The 3d sibling binds its equivalents at PyRxCore/PyGeCurve3d.cpp:1877-1884.
  Proposed fix: Add `PyGeOffsetCurve2d::curve` / `offsetDistance` / `paramDirection` / `transformation` / `setCurve` / `setOffsetDistance` wrappers forwarding to `impObj()`, bind them as `.def("curve", ...)`, `.def("offsetDistance", ...)`, `.def("paramDirection", ...)`, `.def("transformation", ...)`, `.def("setCurve", ...)`, and `.def("setOffsetDistance", ...)` (mirroring PyRxCore/PyGeCurve3d.cpp:1877-1884), and add matching entries to pyrx/PyGe.pyi returning `PyGe.Curve2d` / `float` / `bool` / `PyGe.Matrix2d` and accepting `val: PyGe.Curve2d` / `val: float`.
- [INFO] TEST_GAP — PyRxCore/PyGeCurve2d.cpp:1202 vs AI/Data/classes_without_tests.json:2019-2021
  Evidence: `PyGe.OffsetCurve2d` is listed in AI/Data/classes_without_tests.json:2019-2021 and has no entry in AI/Data/tested_classes.json; no test exercises its bindings (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test class for `PyGe.OffsetCurve2d` covering the constructor, `cast`/`copycast`, and the query/set methods once bound.

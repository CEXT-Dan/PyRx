---
module: PyGe
class: Point3dArray
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3721
binding: PyRxCore/PyAcGe.cpp:1865
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:3758 vs PyRxCore/PyAcGe.cpp:1692
  Evidence: pyi says `isPlanar(self, /) -> tuple[bool, PyGe.Plane]`; `.def` at PyRxCore/PyAcGe.cpp:1871 binds `&PyGePoint3dArrayIsPlanar`, whose signature at PyRxCore/PyAcGe.cpp:1692 returns only `bool` and never constructs or returns a `PyGe.Plane` (the plane normal computed at PyRxCore/PyAcGe.cpp:1724 is used only for the distance test). Root cause: the bare `"isPlanar"` key in pyrx/doc_utils/resources/return_types.json:1246 (`tuple[bool,PyGe.Plane]`) leaks onto this class; it belongs to `PyGeCurve3d::isPlanar`, which returns a tuple (PyRxCore/PyGeCurve3d.cpp:421).
  Proposed fix: Scope the return_types.json entry to `PyGe::Curve3d::isPlanar` (or otherwise stop applying it to `Point3dArray`), regenerate the `.pyi` so `isPlanar` returns `bool` — or, if a plane return is intended, change the C++ wrapper to return `tuple[bool, AcGePlane]` first and regenerate. Do not trust the current `.pyi` return type.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcGe.cpp:1872 vs PyRxCore/PyAcGe.cpp:1518
  Evidence: `.def("transformBy", ..., DSPA.ARGS({ "mat: PyGe.Matrix3d" }, 12594))` reuses doc id 12594 (`acgepoint3d__transformby`, pyrx/doc_utils/resources/docstrings.json:62996), so pyrx/PyGe.pyi:3775-3779 claims the single-point `AcGePoint3d::transformBy` behaviour ("Returns the reference to this point. Result is the same as setToProduct(leftSide, *this)"). The C++ wrapper at PyRxCore/PyAcGe.cpp:1518-1521 is `void` and transforms every element of the array in place, returning nothing.
  Proposed fix: Drop doc id 12594 for this binding (or add a `Point3dArray` transformBy doc id describing the in-place, all-points behaviour) and regenerate the `.pyi` docstring. The parameter name/type and `None` return in the `.pyi` already match the wrapper.
- [INFO] TEST_GAP — PyRxCore/PyAcGe.cpp:1865 vs AI/Data/classes_without_tests.json:2040
  Evidence: `PyGe.Point3dArray` is listed in AI/Data/classes_without_tests.json:2038-2041 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself). No test in `tests/` exercises its array-specific bindings (e.g. `concaveHull`, `convexHull`, `isPlanar`, `sortBy*`, `shortestTour*`).
  Proposed fix: Add a dedicated CAD test class for `PyGe.Point3dArray` covering the bindings above, including the `isPlanar` return value.

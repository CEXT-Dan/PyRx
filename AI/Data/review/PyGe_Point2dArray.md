---
module: PyGe
class: Point2dArray
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3558
binding: PyRxCore/PyAcGe.cpp:798
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcGe.cpp:802 vs PyRxCore/PyAcGe.cpp:585-588 (SDK: M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:44)
  Evidence: `.def("transformBy", ..., DSPA.ARGS({ "mat: PyGe.Matrix2d" }, 12594))` reuses doc id 12594 (`acgepoint3d__transformby`, pyrx/doc_utils/resources/docstrings.json:62995-62997), so pyrx/PyGe.pyi:3590-3594 claims the single-point `AcGePoint3d::transformBy` behaviour ("Returns the reference to this point. Result is the same as setToProduct(leftSide, *this)"). The C++ wrapper at PyRxCore/PyAcGe.cpp:585-588 is `void` and transforms every element of the array in place via `p.transformBy(mat)` (SDK `AcGePoint2d::transformBy(const AcGeMatrix2d&)` at M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:44), returning nothing.
  Proposed fix: Drop doc id 12594 for this binding (or add a `Point2dArray` transformBy doc id describing the in-place, all-points behaviour) and regenerate the `.pyi` docstring. The parameter name/type and `None` return in the `.pyi` already match the wrapper.
- [INFO] TEST_GAP — PyRxCore/PyAcGe.cpp:798 vs AI/Data/classes_without_tests.json:2034-2036
  Evidence: `PyGe.Point2dArray` is listed in AI/Data/classes_without_tests.json:2034-2036 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself). Existing uses in tests/ only exercise the empty constructor plus `append` (tests/test_core/test_PyGe/test_Point3dTree.py:9-13,22-26 and tests/test_core/test_PyDb/test_Ployline.py:113-114); no test exercises its array-specific bindings (e.g. `convexHull*`, `shortestTour*`, `approxShortestTour*`, `sortBy*`, `transformBy`, `to3d`, `extend`, `clear`, `pop_back`).
  Proposed fix: Add a dedicated CAD test class for `PyGe.Point2dArray` covering the bindings above.

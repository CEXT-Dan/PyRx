---
module: PyAx
class: AcadDim3PointAngular
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2413
binding: PyRxCore/PyAcadDimension.cpp:4170
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadDimension.cpp:4173 (binding side) vs PyRxCore/PyAcadDimensionImpl.cpp:4163 (C++/SDK side)
  Evidence: `.def("extLine2EndPoint", ...)` at PyRxCore/PyAcadDimension.cpp:4173 binds `PyAcadDim3PointAngular::extLine2EndPoint` (PyRxCore/PyAcadDimension.cpp:4268-4271, declared PyRxCore/PyAcadDimension.h:800), which calls `impObj()->GetExtLine2EndPoint()`; that impl at PyRxCore/PyAcadDimensionImpl.cpp:4159-4166 calls `impObj()->get_ExtLine1EndPoint(&vtval)` at line 4163, the sibling `ExtLine1` accessor. The SDK declares a distinct `get_ExtLine2EndPoint` at M:\Dev\ArxSdk\ARX2015\inc-x64\axdb.h:85428-85429, separate from `get_ExtLine1EndPoint` at axdb.h:85422-85423. The `.pyi` at pyrx/PyAx.pyi:2446 correctly promises `extLine2EndPoint() -> PyGe.Point3d`, so the getter always returns the first extension line's endpoint.
  Proposed fix: Change PyRxCore/PyAcadDimensionImpl.cpp:4163 to `impObj()->get_ExtLine2EndPoint(&vtval)`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadDimension.cpp:4174 (binding side) vs PyRxCore/PyAcadDimensionImpl.cpp:4172 (C++/SDK side)
  Evidence: `.def("setExtLine2EndPoint", ...)` at PyRxCore/PyAcadDimension.cpp:4174 binds `PyAcadDim3PointAngular::setExtLine2EndPoint` (PyRxCore/PyAcadDimension.cpp:4273-4276, declared PyRxCore/PyAcadDimension.h:801), which calls `impObj()->SetExtLine2EndPoint(val)`; that impl at PyRxCore/PyAcadDimensionImpl.cpp:4168-4173 calls `impObj()->put_ExtLine1EndPoint(vtval)` at line 4172, the sibling `ExtLine1` accessor. The SDK declares a distinct `put_ExtLine2EndPoint` at M:\Dev\ArxSdk\ARX2015\inc-x64\axdb.h:85431-85432, separate from `put_ExtLine1EndPoint` at axdb.h:85425-85426. The `.pyi` at pyrx/PyAx.pyi:2478 correctly promises `setExtLine2EndPoint(endpoint: PyGe.Point3d)`, so the setter overwrites the first extension line's endpoint and leaves the second unchanged.
  Proposed fix: Change PyRxCore/PyAcadDimensionImpl.cpp:4172 to `impObj()->put_ExtLine2EndPoint(vtval)`.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:4170 (binding side) vs AI/Data/classes_without_tests.json:82-85 (C++/SDK side)
  Evidence: `PyAx.AcadDim3PointAngular` is listed in AI/Data/classes_without_tests.json:82-85 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. It also explains why the two `ExtLine2EndPoint` copy-paste defects above were not caught.
  Proposed fix: Add a dedicated CAD test for `AcadDim3PointAngular` covering `extLine1EndPoint`/`setExtLine1EndPoint` and `extLine2EndPoint`/`setExtLine2EndPoint` independently, plus the remaining getters/setters.

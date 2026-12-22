---
module: PyBr
class: Edge
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:134
binding: PyRxCore/PyBrEntity.cpp:495
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrEntity.cpp:495 (binding side) vs M:\Dev\ArxSdk\ARX2026\utils\brep\inc\bredge.h:171 (C++/SDK side)
  Evidence: The `class_<PyBrEdge>` chain at PyRxCore/PyBrEntity.cpp:495-504 and the `.pyi` slice at pyrx/PyBr.pyi:134-153 bind only `getCurveType`, `getCurve`, `getOrientToCurve`, `getVertex1`, `getVertex2`, `className`, and `desc`; there is no `getCurveAsNurb`. The header leaves it commented out at PyRxCore/PyBrEntity.h:141-142 with a stale TODO claiming an `AcGeNurbCurve3d` wrapper is required, but `PyGeNurbCurve3d` now exists (PyRxCore/PyGeSplineEnt3d.h:75, with a `const AcGeNurbCurve3d&` constructor at PyRxCore/PyGeSplineEnt3d.h:80). The SDK declares `getCurveAsNurb(AcGeNurbCurve3d&, const double* fitTolRequired = NULL, double* fitTolAchieved = NULL) const` at M:\Dev\ArxSdk\ARX2026\utils\brep\inc\bredge.h:171-173 (same in ARX2028). The deprecated `getPointRelationToEdge`/`getCurveRelationToEdge` at M:\Dev\ArxSdk\ARX2026\utils\brep\inc\bredge.h:167-168 are not flagged: the SDK marks them deprecated in favour of the inherited `Entity` containment queries. All bound wrappers otherwise match the SDK: `getCurveType`/`getCurve`/`getOrientToCurve`/`getVertex1`/`getVertex2` at PyRxCore/PyBrEntity.cpp:527-562 use the correct `impObj()` receiver, out-parameters, and return types for M:\Dev\ArxSdk\ARX2026\utils\brep\inc\bredge.h:157-164.
  Proposed fix: Add `PyBrEdge::getCurveAsNurb` wrapper(s) forwarding to `impObj()->getCurveAsNurb(...)` (guarded consistently with `PyGeNurbCurve3d` availability), bind it in `makePyBrEdgeWrapper`, and regenerate the `.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:495 (binding side) vs AI/Data/classes_without_tests.json:418 (C++/SDK side)
  Evidence: `Edge` is listed in AI/Data/classes_without_tests.json:418-421 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `getCurve`, `getCurveType`, `getOrientToCurve`, `getVertex1`, and `getVertex2`.

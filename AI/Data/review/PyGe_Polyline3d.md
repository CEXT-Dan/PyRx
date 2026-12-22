---
module: PyGe
class: Polyline3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4083
binding: PyRxCore/PyGeSplineEnt3d.cpp:694
---
## Findings
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyGeSplineEnt3d.cpp:706 (binding side) vs PyRxCore/PyGeSplineEnt3d.h:180 (C++/SDK side)
  Evidence: The binding at PyRxCore/PyGeSplineEnt3d.cpp:706 uses `DS.SARGS({ "otherObject: PyGe.Entity3d" })` and the `.pyi` therefore declares `className(otherObject: PyGe.Entity3d, /)` at pyrx/PyGe.pyi:4113, but the wrapper declaration at PyRxCore/PyGeSplineEnt3d.h:180 and body at PyRxCore/PyGeSplineEnt3d.cpp:767-770 take no parameter (`static std::string className()`, returning `"AcGePolyline3d"`); `DS.SARGS` affects only the doc/stub, not the Boost signature, so a call per the stub fails at runtime.
  Proposed fix: Change the binding at PyRxCore/PyGeSplineEnt3d.cpp:706 to `DS.SARGS()` and regenerate pyrx/PyGe.pyi:4113 as `def className() -> str: ...`.
- [INFO] TEST_GAP — PyRxCore/PyGeSplineEnt3d.cpp:694 (binding side) vs AI/Data/classes_without_tests.json:2066-2069 (C++/SDK side)
  Evidence: `PyGe.Polyline3d` is listed in AI/Data/classes_without_tests.json:2066-2069; the `Polyline3d` entry in AI/Data/tested_classes.json:404-409 is `PyDb.Polyline3d`, a different class. Context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the `PyGe.Polyline3d` constructor overloads and `numFitPoints`/`fitPointAt`/`setFitPointAt`.

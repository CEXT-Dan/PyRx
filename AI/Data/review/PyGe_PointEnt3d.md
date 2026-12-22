---
module: PyGe
class: PointEnt3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3814
binding: PyRxCore/PyGePointEnt3d.cpp:13
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGePointEnt3d.cpp:13 (binding side) vs AI/Data/classes_without_tests.json:2046-2049 (C++/SDK side)
  Evidence: `PointEnt3d` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyGePointEnt3d.cpp:13 matches the non-instantiable `__init__` at pyrx/PyGe.pyi:3815-3819; `point3d` at PyRxCore/PyGePointEnt3d.cpp:14 forwards to `AcGePointEnt3d::point3d()` at PyRxCore/PyGePointEnt3d.cpp:26-29, matching the SDK `AcGePoint3d point3d() const` at M:\Dev\ArxSdk\ARX2028\inc\gepent3d.h:30 and the pyi at pyrx/PyGe.pyi:3827; `cast`/`copycast`/`className` at PyRxCore/PyGePointEnt3d.cpp:15-17 match the pyi at pyrx/PyGe.pyi:3822-3826 and the wrapper bodies at PyRxCore/PyGePointEnt3d.cpp:31-44 (including `className()` returning `"AcGePointEnt3d"`).
  Proposed fix: Add a CAD test exercising `point3d()`, `cast()`, `copycast()`, and `className()` via a concrete subclass (e.g. `PointOnCurve3d` or `Position3d`), since `PointEnt3d` itself is abstract/non-instantiable.

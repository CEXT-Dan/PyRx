---
module: PyGe
class: PointOnCurve3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3886
binding: PyRxCore/PyGePointEnt3d.cpp:74
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGePointEnt3d.cpp:74 (binding side) vs AI/Data/classes_without_tests.json:2054-2057 (C++/SDK side)
  Evidence: `PyGe.PointOnCurve3d` is listed in AI/Data/classes_without_tests.json:2054-2057 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself). The binding itself matches across layers: constructors at PyRxCore/PyGePointEnt3d.cpp:75-77 match the wrapper ctors at PyRxCore/PyGePointEnt3d.cpp:97-110 and the SDK `AcGePointOnCurve3d()` / `(const AcGeCurve3d&)` / `(const AcGeCurve3d&, double)` at M:\Dev\ArxSdk\ARX2021\inc\geponc3d.h:30-32; `point`/`deriv` overloads at PyRxCore/PyGePointEnt3d.cpp:80-85 match the wrapper bodies at PyRxCore/PyGePointEnt3d.cpp:132-172 and the SDK overloads at M:\Dev\ArxSdk\ARX2021\inc\geponc3d.h:46-55; `curve`/`parameter`/`isSingular`/`curvature`/`setCurve`/`setParameter` at PyRxCore/PyGePointEnt3d.cpp:78-90 match the wrapper bodies at PyRxCore/PyGePointEnt3d.cpp:122-215 and the SDK at M:\Dev\ArxSdk\ARX2021\inc\geponc3d.h:41-66; `cast`/`copycast`/`className` at PyRxCore/PyGePointEnt3d.cpp:91-93 match the own wrapper declarations at PyRxCore/PyGePointEnt3d.h:57-59.
  Proposed fix: Add a dedicated CAD test class for `PyGe.PointOnCurve3d` covering the three constructors, `curve`/`parameter`, all `point` and `deriv` overloads, `isSingular`/`curvature` (both overloads), `setCurve`/`setParameter`, and `cast`/`copycast`/`className`.

---
module: PyGe
class: Ray3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4231
binding: PyRxCore/PyGeLinearEnt3d.cpp:612
---
## Findings
- [INFO] WRAPPER_BODY — PyRxCore/PyGeLinearEnt3d.cpp:591 (binding side) vs PyRxCore/PyGeLinearEnt3d.cpp:580 (C++/SDK side)
  Evidence: `PyGeRay3dpickle::setstate` reports `"Invalid state for LineSeg3d"` at PyRxCore/PyGeLinearEnt3d.cpp:591, a copy-paste from a sibling pickle, although the struct at PyRxCore/PyGeLinearEnt3d.cpp:580 is for `PyGeRay3d` (bound via `.def_pickle(PyGeRay3dpickle())` at PyRxCore/PyGeLinearEnt3d.cpp:618, `__setstate__` at pyrx/PyGe.pyi:4258) and the state layout/order (`getStartPoint()`, `direction()` at PyRxCore/PyGeLinearEnt3d.cpp:581-586, restored via `set1` at PyRxCore/PyGeLinearEnt3d.cpp:597) is otherwise correct. The SDK class is `AcGeRay3d` at M:\Dev\ArxSdk\ARX2027\inc\geray3d.h:26.
  Proposed fix: Change the message to `"Invalid state for Ray3d"`.
- [INFO] TEST_GAP — PyRxCore/PyGeLinearEnt3d.cpp:612 (binding side) vs AI/Data/classes_without_tests.json:2082-2085 (C++/SDK side)
  Evidence: `PyGe.Ray3d` is listed in AI/Data/classes_without_tests.json:2082-2085; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the three `__init__` overloads, both `set` overloads, `cast`/`copycast`/`className`, and pickle round-trip.

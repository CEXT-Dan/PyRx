---
module: PyGe
class: Ray2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4190
binding: PyRxCore/PyGeLinearEnt2d.cpp:525
---
## Findings
- [INFO] WRAPPER_BODY — PyRxCore/PyGeLinearEnt2d.cpp:504 vs PyRxCore/PyGeLinearEnt2d.cpp:493
  Evidence: `PyGeRay2dpickle::setstate` reports `"Invalid state for LineSeg3d"` at PyRxCore/PyGeLinearEnt2d.cpp:504, a copy-paste from a sibling pickle, although the struct at PyRxCore/PyGeLinearEnt2d.cpp:493 is for `PyGeRay2d` (bound via `.def_pickle(PyGeRay2dpickle())` at PyRxCore/PyGeLinearEnt2d.cpp:531, `__setstate__` at pyrx/PyGe.pyi:4217) and the state layout/order (`getStartPoint()`, `direction()` at PyRxCore/PyGeLinearEnt2d.cpp:494-499, restored via `set1` at PyRxCore/PyGeLinearEnt2d.cpp:510) is otherwise correct.
  Proposed fix: Change the message to `"Invalid state for Ray2d"`.
- [INFO] TEST_GAP — PyRxCore/PyGeLinearEnt2d.cpp:525 vs AI/Data/classes_without_tests.json:2078-2081
  Evidence: `PyGe.Ray2d` is listed in AI/Data/classes_without_tests.json:2078-2081 (context only; not a defect by itself).
  Proposed fix: Add a CAD test covering the three `__init__` overloads, both `set` overloads, `cast`/`copycast`/`className`, and pickle round-trip.

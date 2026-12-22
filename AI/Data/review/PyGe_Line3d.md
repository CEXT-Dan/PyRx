---
module: PyGe
class: Line3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2574
binding: PyRxCore/PyGeLinearEnt3d.cpp:306
---
## Findings
- [INFO] WRAPPER_BODY — PyRxCore/PyGeLinearEnt3d.cpp:284 vs PyRxCore/PyGeLinearEnt3d.cpp:273
  Evidence: `PyGeLine3dpickle::setstate` reports `"Invalid state for LineSeg3d"` at PyRxCore/PyGeLinearEnt3d.cpp:284, a copy-paste from the `PyGeLineSeg3dpickle` message at PyRxCore/PyGeLinearEnt3d.cpp:408, although the struct at PyRxCore/PyGeLinearEnt3d.cpp:273 is for `Line3d` and the state layout/order (`getStartPoint()`, `direction()` at lines 274-278, restored via `set1` at lines 288-290) is otherwise correct.
  Proposed fix: Change the message to `"Invalid state for Line3d"`.
- [INFO] TEST_GAP — PyRxCore/PyGeLinearEnt3d.cpp:306 (binding side) vs AI/Data/classes_without_tests.json:1994-1997 (C++/SDK side)
  Evidence: `Line3d` is listed in `classes_without_tests.json` (also `AI/Data/classes_without_tests.md:536`) and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a dedicated test covering the constructors, `set` overloads, `kXAxis`/`kYAxis`/`kZAxis`, `cast`/`copycast`, and pickle round-trip.

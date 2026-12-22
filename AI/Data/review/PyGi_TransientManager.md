---
module: PyGi
class: TransientManager
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:1084
binding: PyRxCore/PyGiTransientManager.cpp:10
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGiTransientManager.cpp:10 (binding side) vs AI/Data/classes_without_tests.json:2174-2177 (C++/SDK side)
  Evidence: `PyGi` / `TransientManager` is listed in `AI/Data/classes_without_tests.json:2174-2177` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyGiTransientManager.cpp:11 matches `__init__` at pyrx/PyGi.pyi:1085 and the default constructor delegating to `acgiGetTransientManager()` at PyRxCore/PyGiTransientManager.cpp:24-27; all eight methods (`addTransient`, `eraseTransient`, `eraseTransients`, `updateTransient`, `addChildTransient`, `eraseChildTransient`, `updateChildTransient`, `getFreeSubDrawingMode`, plus static `current`) have matching parameter order/types/defaults (none) and returns in the `.def` chain at PyRxCore/PyGiTransientManager.cpp:12-20, the header at PyRxCore/PyGiTransientManager.h:15-23, the pyi at pyrx/PyGi.pyi:1087-1145, and the SDK `AcGiTransientManager` at M:\Dev\ArxSdk\ARX2027\inc\acgitransient.h:36-65; wrapper bodies at PyRxCore/PyGiTransientManager.cpp:34-80 forward arguments in SDK order, and `getFreeSubDrawingMode` at PyRxCore/PyGiTransientManager.cpp:69-75 correctly passes a local copy by reference to the SDK `int& subDrawingMode` and returns `(res, _subDrawingMode)`.
  Proposed fix: Add a CAD test exercising `current()`, `addTransient`/`eraseTransient`/`eraseTransients`, `updateTransient`, the child-transient add/erase/update methods, and `getFreeSubDrawingMode`.

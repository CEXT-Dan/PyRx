---
module: PyGs
class: GsManager
verdict: FINDINGS
pyi: pyrx/PyGs.pyi:59
binding: PyRxCore/PyGsManager.cpp:11
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGsManager.cpp:11 (binding side) vs AI/Data/classes_without_tests.json:2206-2209 (C++/SDK side)
  Evidence: `GsManager` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyGsManager.cpp:12 matches the no-arg `__init__` at pyrx/PyGs.pyi:60 and `PyGsManager()` at PyRxCore/PyGsManager.h:13 / PyRxCore/PyGsManager.cpp:17-20, whose `acgsGetGsManager()` call matches the default-argument declaration at M:\Dev\ArxSdk\ARX2028\inc\acgs.h:170; `className` at PyRxCore/PyGsManager.cpp:13 (`.staticmethod`) matches the `@staticmethod` at pyrx/PyGs.pyi:62-63, the `static std::string className()` declaration at PyRxCore/PyGsManager.h:14, and the body returning `"AcGsManager"` at PyRxCore/PyGsManager.cpp:22-25 for the SDK class at M:\Dev\ArxSdk\ARX2028\inc\AcGsManager.h:30.
  Proposed fix: Add a CAD test exercising `GsManager()` and `GsManager.className()`.

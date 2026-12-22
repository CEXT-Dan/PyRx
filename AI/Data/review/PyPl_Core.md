---
module: PyPl
class: Core
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:100
binding: PyRxCore/PlCore.cpp:12
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PlCore.cpp:12 (binding side) vs AI/Data/classes_without_tests.json:2219-2220 (C++/SDK side)
  Evidence: `PyPl.Core` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2219-2220 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PlCore.cpp:13, `processPlotState` at PyRxCore/PlCore.cpp:14, `publishExecute` at PyRxCore/PlCore.cpp:15, and `className` at PyRxCore/PlCore.cpp:16 match `pyrx/PyPl.pyi:101-110` and the declarations at PyRxCore/PlCore.h:12-14; the bodies at PyRxCore/PlCore.cpp:20-33 forward to `acplProcessPlotState()` (M:\Dev\ArxSdk\ARX2026\inc\AcPlPlotFactory.h:49) and `acplPublishExecute(*dsdDataObj.impObj(), pConfig.impObj(), bShowPlotProgress)` (M:\Dev\ArxSdk\ARX2026\inc\acplmisc.h:27-28).
  Proposed fix: Add a CAD test exercising `Core()`, `Core.processPlotState()`, `Core.publishExecute()`, and `Core.className()`.

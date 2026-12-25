---
module: PyPl
class: PrecisionEntry
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:568
binding: PyRxCore/PyPlObject.cpp:1512
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyPlObject.cpp:1529 vs PyRxCore/PyPlObject.cpp:1625
  Evidence: `.def("setMonoResolution", ...)` uses `DS.ARGS({ "val:type" })`, propagated to pyrx/PyPl.pyi:592 `def setMonoResolution(self, val: type, /) -> None`, but the wrapper takes `int nMonoResolution` (PyRxCore/PyPlObject.cpp:1625, PyRxCore/PyPlObject.h:317) and forwards it to SDK `setMonoResolution(int nMonoResolution)` at M:\Dev\ArxSdk\ARX2027\inc\AcPlPrecisionEntry.h:59 (getter `monoResolution()` likewise `int` at M:\Dev\ArxSdk\ARX2027\inc\AcPlPrecisionEntry.h:58). The runtime binding is correct; only the doc/typing layer says `type`. Siblings use `val:int` (e.g. PyRxCore/PyPlObject.cpp:1525, PyRxCore/PyPlObject.cpp:1527).
  Proposed fix: Change `DS.ARGS({ "val:type" })` to `DS.ARGS({ "val:int" })` at PyRxCore/PyPlObject.cpp:1529 and regenerate the pyi so pyrx/PyPl.pyi:592 reads `val: int`.
- [INFO] TEST_GAP — PyRxCore/PyPlObject.cpp:1512 vs AI/Data/classes_without_tests.json:2270-2273
  Evidence: `PyPl.PrecisionEntry` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:2270-2273 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound getters/setters (`title`/`setTitle`, `description`/`setDescription`, `unitType`/`setUnitType`, `unitScale`/`setUnitScale`, `desiredPrecision`/`setDesiredPrecision`, `gradientResolution`/`setGradientResolution`, `colorResolution`/`setColorResolution`, `monoResolution`/`setMonoResolution`) and static `desc()`/`className()`.

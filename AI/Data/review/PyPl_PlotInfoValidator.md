---
module: PyPl
class: PlotInfoValidator
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:425
binding: PyRxCore/PyPlObject.cpp:1233
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyPlObject.cpp:1240 vs PyRxCore/PyPlObject.cpp:1336
  Evidence: `.def("setDefMediaGroupWeight", ...)` uses `DS.ARGS({ "val:int" })`, propagated to pyrx/PyPl.pyi:459 `def setDefMediaGroupWeight(self, val: int, /)`, but the wrapper takes no arguments (PyRxCore/PyPlObject.cpp:1336, PyRxCore/PyPlObject.h:265) and calls the no-argument overload `impObj()->setMediaGroupWeight()` (PyRxCore/PyPlObject.cpp:1341), which uses the SDK default `setMediaGroupWeight(unsigned int weight = DEFAULT_MEDIA_GROUP_WEIGHT)` at M:\Dev\ArxSdk\ARX2027\inc\AcPlPlotInfoValidator.h:78. The runtime binding is correct; only the doc/typing layer says it takes `val`. Sibling `setDef*` bindings correctly use `DS.ARGS()` (e.g. PyRxCore/PyPlObject.cpp:1243).
  Proposed fix: Change `DS.ARGS({ "val:int" })` to `DS.ARGS()` at PyRxCore/PyPlObject.cpp:1240 and regenerate the pyi so pyrx/PyPl.pyi:459 reads `def setDefMediaGroupWeight(self, /) -> None`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyPlObject.cpp:1247 vs PyRxCore/PyPlObject.cpp:1391
  Evidence: `.def("mediaBoundsWeight", ...)` uses `DS.ARGS({ "val:int" })`, propagated to pyrx/PyPl.pyi:453 `def mediaBoundsWeight(self, val: int, /) -> int`, but the wrapper takes no arguments (PyRxCore/PyPlObject.cpp:1391, PyRxCore/PyPlObject.h:272) and returns `impObj()->mediaBoundsWeight()` (PyRxCore/PyPlObject.cpp:1393), matching SDK `unsigned int mediaBoundsWeight() const` at M:\Dev\ArxSdk\ARX2027\inc\AcPlPlotInfoValidator.h:85. The runtime binding is correct; only the doc/typing layer says it takes `val`. Sibling getters correctly use `DS.ARGS()` (e.g. PyRxCore/PyPlObject.cpp:1241, 1250).
  Proposed fix: Change `DS.ARGS({ "val:int" })` to `DS.ARGS()` at PyRxCore/PyPlObject.cpp:1247 and regenerate the pyi so pyrx/PyPl.pyi:453 reads `def mediaBoundsWeight(self, /) -> int`.
- [INFO] TEST_GAP — pyrx/PyPl.pyi:425 vs AI/Data/classes_without_tests.json:2260
  Evidence: `PlotInfoValidator` is listed in `AI/Data/classes_without_tests.json` and absent from `AI/Data/tested_classes.json`; context only, not a defect by itself. All other wrapper bodies (validate, isCustomPossible, matchingPolicy, and the remaining weight/threshold getters and setters) forward to the correctly named SDK member with matching arguments.
  Proposed fix: Add scoped tests for the bound getters/setters and `validate`/`isCustomPossible` in a later test pass; no binding change required for this gap alone.

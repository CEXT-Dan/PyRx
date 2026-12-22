---
module: PyPl
class: PlotConfigInfo
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:303
binding: PyRxCore/PyPlObject.cpp:1654
---
## Findings
- [WARNING] OVERLOAD — pyrx/PyPl.pyi:304 vs PyRxCore/PyPlObject.cpp:1656
  Evidence: pyi shows only one `__init__(self, /)`; `.def` chain also binds `init<const std::string&, const std::string&, DeviceType>()` (PyRxCore/PyPlObject.cpp:1656), backed by wrapper ctor PyRxCore/PyPlObject.cpp:1675-1678 / PyRxCore/PyPlObject.h:332 matching SDK `AcPlPlotConfigInfo(const ACHAR*, const ACHAR*, DeviceType)` at M:\Dev\ArxSdk\ARX2027\inc\AcPlPlotConfigMgr.h:37-39. The 3-argument constructor is reachable from Python but absent from the `@overload` set.
  Proposed fix: Add a second `@overload` `__init__` to the pyi for `(str, str, DeviceType)` (param names from PyRxCore/PyPlObject.h:332: `pDevName`, `pFullPath`, `devType`) by regenerating the pyi; do not hand-edit only the stub if generation is the source of truth.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyPlObject.cpp:1664 vs PyRxCore/PyPlObject.cpp:1729
  Evidence: `.def("setDeviceId", ...)` uses `DS.ARGS({ "val:type" })`, propagated to pyrx/PyPl.pyi:322 `def setDeviceId(self, val: type, /)`, but the wrapper takes `const std::string& pDevId` (PyRxCore/PyPlObject.cpp:1729, PyRxCore/PyPlObject.h:343) and forwards `utf8_to_wstr(pDevId).c_str()` to SDK `setDeviceId(const ACHAR*)` at M:\Dev\ArxSdk\ARX2027\inc\AcPlPlotConfigMgr.h:77. The runtime binding is correct; only the doc/typing layer says `type`. Siblings use `val:str` (e.g. PyRxCore/PyPlObject.cpp:1658).
  Proposed fix: Change `DS.ARGS({ "val:type" })` to `DS.ARGS({ "val:str" })` at PyRxCore/PyPlObject.cpp:1664 and regenerate the pyi so pyrx/PyPl.pyi:322 reads `val: str`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyPlObject.h:334 vs PyRxCore/PyPlObject.cpp:1680
  Evidence: The internal pointer constructor is declared/defined as `PyPlPlotConfigInfo(AcPlPlotInfoValidator* ptr, bool autoDelete)` (PyRxCore/PyPlObject.h:334, PyRxCore/PyPlObject.cpp:1680-1683), a copy of the sibling `PyPlPlotInfoValidator` constructor at PyRxCore/PyPlObject.cpp:1297. It should take `AcPlPlotConfigInfo*`; delegating the validator pointer to `PyPlObject(ptr, autoDelete)` would make `impObj()`'s `static_cast<AcPlPlotConfigInfo*>` (PyRxCore/PyPlObject.cpp:1748-1753) an invalid cast. No caller exists in the repo and it is not exposed via `init<>`, so it is currently latent/dead, not reachable from Python.
  Proposed fix: Change the parameter type to `AcPlPlotConfigInfo*` in both PyRxCore/PyPlObject.h:334 and PyRxCore/PyPlObject.cpp:1680, or delete the unused constructor.
- [INFO] TEST_GAP — pyrx/PyPl.pyi:303 vs AI/Data/classes_without_tests.json:2240
  Evidence: `PlotConfigInfo` is listed in `AI/Data/classes_without_tests.json` and absent from `AI/Data/tested_classes.json`; context only, not a defect by itself. The `deviceId`/`setDeviceId` host guard (PyRxCore/PyPlObject.cpp:1722-1736, throwing `PyNotimplementedByHost` on BRX/GRX 270) is consistent with the BRX V27 SDK header lacking `deviceId`/`setDeviceId` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcPl\AcPlPlotConfigInfo.h:11-31), so it is not flagged.
  Proposed fix: Add scoped tests for the bound getters/setters and the 3-argument constructor in a later test pass; no binding change required for this gap alone.

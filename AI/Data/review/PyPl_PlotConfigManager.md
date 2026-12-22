---
module: PyPl
class: PlotConfigManager
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:327
binding: PyRxCore/PyPlPlotConfigManager.cpp:11
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyPl.pyi:334 vs PyRxCore/PyPlPlotConfigManager.cpp:18
  Evidence: pyi says `def getStdConfigName(self, /) -> str` (no parameter) / .def binds `&PyPlPlotConfigManager::getStdConfigName` at PyRxCore/PyPlPlotConfigManager.cpp:18 with no `DS.ARGS`/`arg()` / C++ requires one parameter: `PyPlPlotConfigManager::getStdConfigName(AcPlPlotConfigManager::StdConfigs stdConfig)` at PyRxCore/PyPlPlotConfigManager.h:23, body at PyRxCore/PyPlPlotConfigManager.cpp:126, SDK `virtual const ACHAR * getStdConfigName(StdConfigs stdConfig)` at M:\Dev\ArxSdk\ARX2026\inc\AcPlPlotConfigMgr.h:145. A caller following the .pyi gets a missing-argument error at runtime.
  Proposed fix: Change the .pyi to `def getStdConfigName(self, stdConfig: PyPl.StdConfigs, /) -> str: ...` and add `DS.ARGS({ "stdConfig:PyPl.StdConfigs" })` (or `arg("stdConfig")`) to the .def at PyRxCore/PyPlPlotConfigManager.cpp:18 so stub generation retains the parameter.
- [INFO] TEST_GAP — PyRxCore/PyPlPlotConfigManager.cpp:11 vs AI/Data/classes_without_tests.json:2244
  Evidence: binding chain at PyRxCore/PyPlPlotConfigManager.cpp:11 is not covered by the test suite; PyPl.PlotConfigManager is listed in AI/Data/classes_without_tests.json:2242-2245 and absent from AI/Data/tested_classes.json. Context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising all bound methods, especially `getStdConfigName` with a `PyPl.StdConfigs` value.

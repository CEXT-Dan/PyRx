---
module: PyPl
class: PlotInfo
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:379
binding: PyRxCore/PyPlObject.cpp:860
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyPlObject.cpp:869 vs PyRxCore/PyPlObject.cpp:927-930 (SDK: M:\Dev\ArxSdk\ARX2027\inc\AcPlPlotInfo.h:86)
  Evidence: pyi says `setValidatedSettings(val: PyDb.PlotSettings) -> None` (pyrx/PyPl.pyi:420) / `.def` binds `setValidatedSettings` to `&PyPlPlotInfo::setValidatedSettings` (PyRxCore/PyPlObject.cpp:869) / C++ calls `impObj()->setOverrideSettings(pValidatedSettings.impObj())` instead of `setValidatedSettings`, and discards the SDK `Acad::ErrorStatus` return (PyRxCore/PyPlObject.cpp:929); header declares the wrapper as `setValidatedSettings` (PyRxCore/PyPlObject.h:186).
  Proposed fix: call `PyThrowBadEs(impObj()->setValidatedSettings(pValidatedSettings.impObj()))`, mirroring `copyFrom` at PyRxCore/PyPlObject.cpp:894.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:2256 vs pyrx/PyPl.pyi:379
  Evidence: `PyPl.PlotInfo` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; no binding defect is implied by this alone.
  Proposed fix: add a test covering `setValidatedSettings` (and the other setters/getters) once the BLOCKER above is fixed.

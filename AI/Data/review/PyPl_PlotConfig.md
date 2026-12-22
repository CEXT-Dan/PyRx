---
module: PyPl
class: PlotConfig
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:269
binding: PyRxCore/PyPlObject.cpp:1003
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyPlObject.cpp:1003 (binding side) vs AI/Data/classes_without_tests.json:2234-2237 (C++/SDK side)
  Evidence: `PlotConfig` is listed in `AI/Data/classes_without_tests.json` at lines 2234-2237, so no CAD test covers this binding chain (context only; not a defect by itself). The binding itself matches across layers: `no_init` at PyRxCore/PyPlObject.cpp:1003 matches the non-instantiable `__init__` at pyrx/PyPl.pyi:270-274; the 16 bound methods at PyRxCore/PyPlObject.cpp:1004-1019 match the `.pyi` at pyrx/PyPl.pyi:288-301, the wrapper declarations at PyRxCore/PyPlObject.h:209-224, and the wrapper bodies at PyRxCore/PyPlObject.cpp:1040-1143 forwarding to the SDK `AcPlPlotConfig` declarations at M:\Dev\ArxSdk\ARX2028\inc\AcPlPlotConfig.h:48-99 (including `getDescriptionFields` argument order, `setPlotToFile`/`getDefaultFileExtension` `ErrorStatus` handling, and the `PlotToFileCapability` values at M:\Dev\ArxSdk\ARX2028\inc\AcPlPlotConfig.h:34-38 bound at PyRxCore/PyPlObject.cpp:1022-1027); argument names in `DS.ARGS` at PyRxCore/PyPlObject.cpp:1010-1011 and :1014, :1017 match the `.pyi` parameter names.
  Proposed fix: Add a CAD test exercising `PlotConfig` via `PlotConfigManager.getCurrentConfig()` / `setCurrentConfig()`, covering the getters, `getMediaBounds`, `isPlotToFile`/`setPlotToFile`, and `plotToFileCapability`.

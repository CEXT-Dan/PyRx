---
module: PyPl
class: PlotFactory
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:363
binding: PyRxCore/PyPlObject.cpp:15
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyPlObject.cpp:16-17 vs pyrx/PyPl.pyi:373 and M:\Dev\ArxSdk\ARX2024\inc\AcPlPlotFactory.h:35-36
  Evidence: pyi says a single `@staticmethod def createPreviewEngine(flags: int = 1, /) -> PlotEngine` (pyrx/PyPl.pyi:373), but the binding is two overloads: a 0-arg `createPreviewEngine1` at PyRxCore/PyPlObject.cpp:16 with no `DS.SARGS` and no `.staticmethod(...)`, and a 1-arg `createPreviewEngine2(long flags)` at PyRxCore/PyPlObject.cpp:17 (declared PyRxCore/PyPlObject.h:23) whose `DS.SARGS({ "flags : int = 1" })` claims a default while the `.def` supplies no `arg("flags") = 1`. The SDK has one function, `createPreviewEngine(AcPlPlotEngine*&, long nPreviewFlags = kShowPlot)` with `kShowPlot = 0x0001` (M:\Dev\ArxSdk\ARX2024\inc\AcPlPlotFactory.h:28-29,35-36). The wrapper bodies are otherwise correct — `createPreviewEngine1` at PyRxCore/PyPlObject.cpp:31-36 relies on the SDK default and `createPreviewEngine2` at PyRxCore/PyPlObject.cpp:38-43 forwards `flags` — so calls per the pyi work only because the undocumented 0-arg overload covers the no-argument case, not because the 1-arg overload has a default. `createPublishEngine` (PyRxCore/PyPlObject.cpp:18,45-50), `processPlotState` (PyRxCore/PyPlObject.cpp:19,52-55; SDK `acplProcessPlotState()` at M:\Dev\ArxSdk\ARX2024\inc\AcPlPlotFactory.h:49), `className` (PyRxCore/PyPlObject.cpp:20,57-60), the `no_init` at PyRxCore/PyPlObject.cpp:15, and the `ProcessPlotState` enum at PyRxCore/PyPlObject.cpp:23-28 all match.
  Proposed fix: Collapse `createPreviewEngine` to one `.def` binding a single wrapper with `arg("flags") = 1`, `DS.SARGS({ "flags: int = 1" })` and `.staticmethod("createPreviewEngine")`, forwarding `flags` to the SDK; or, if keeping the split, add `DS.SARGS()` and `.staticmethod("createPreviewEngine")` to the 0-arg `.def` at PyRxCore/PyPlObject.cpp:16 and drop the `= 1` default claim from the 1-arg `DS.SARGS` at PyRxCore/PyPlObject.cpp:17.
- [INFO] TEST_GAP — PyRxCore/PyPlObject.cpp:15 vs AI/Data/classes_without_tests.json:2250-2253
  Evidence: `PyPl` / `PlotFactory` is listed in AI/Data/classes_without_tests.json:2250-2253 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `PlotFactory.createPreviewEngine()` and `createPreviewEngine(flags)`, `createPublishEngine()`, `processPlotState()`, and `className()`.

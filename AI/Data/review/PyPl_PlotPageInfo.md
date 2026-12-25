---
module: PyPl
class: PlotPageInfo
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:489
binding: PyRxCore/PyPlObject.cpp:1158
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyPlObject.cpp:1160-1164 (binding side) vs PyRxCore/PyPlObject.h:239-243 (C++/SDK side)
  Evidence: The five `.def`s at PyRxCore/PyPlObject.cpp:1160-1164 (`entityCount`, `rasterCount`, `oleObjectCount`, `gradientCount`, `shadedViewportType`) use `DS.SARGS()` and `.staticmethod(...)`, and the `.pyi` mirrors them as `@staticmethod` with no `self` at pyrx/PyPl.pyi:511, 513, 515, 517, 519. But the wrappers are non-static instance methods `Adesk::Int32 <name>() const` at PyRxCore/PyPlObject.h:239-243, each implemented by dereferencing `impObj()` at PyRxCore/PyPlObject.cpp:1185-1208, and the SDK declares the same non-static `const` members returning `Adesk::Int32` at M:\Dev\ArxSdk\ARX2026\inc\AcPlPlotEngine.h:53-57 (BRX: `long` at M:\Dev\ArxSdk\BRXSDK16\inc\AcPl\AcPlPlotPageInfo.h:15-19). A class-level call therefore has no instance/`impObj()` to read through; the names, arity, and `int` return types themselves match.
  Proposed fix: Remove `.staticmethod("<name>")` and `DS.SARGS()` from all five `.def`s at PyRxCore/PyPlObject.cpp:1160-1164 (use `DS.ARGS()`), and regenerate the `.pyi` entries as regular `def <name>(self, /) -> int` instance methods.
- [INFO] TEST_GAP — PyRxCore/PyPlObject.cpp:1158 (binding side) vs AI/Data/classes_without_tests.json:2262-2265 (C++/SDK side)
  Evidence: `PlotPageInfo` is listed in `AI/Data/classes_without_tests.json:2262-2265` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The remaining bindings were otherwise verified: `init<>` at PyRxCore/PyPlObject.cpp:1159 matches `__init__(self, /)` at pyrx/PyPl.pyi:490 and the owning default constructor at PyRxCore/PyPlObject.cpp:1170-1173 forwarding to `new AcPlPlotPageInfo()` (SDK default constructor at M:\Dev\ArxSdk\ARX2026\inc\AcPlPlotEngine.h:50); `desc`/`className` at PyRxCore/PyPlObject.cpp:1165-1166 are correctly static (`static` at PyRxCore/PyPlObject.h:244-245), with `desc()` delegating to `AcPlPlotPageInfo::desc()` at PyRxCore/PyPlObject.cpp:1210-1213 and `className()` returning `"AcPlPlotPageInfo"` at PyRxCore/PyPlObject.cpp:1215-1218; each of the five wrapper bodies at PyRxCore/PyPlObject.cpp:1185-1208 forwards to the same-named `impObj()` member with no swaps; `__reduce__` at pyrx/PyPl.pyi:497 is a generated stub entry, not a separate `.def`. There are no properties, defaults, or overloads in this class's own chain.
  Proposed fix: Add a CAD test exercising instance `entityCount`/`rasterCount`/`oleObjectCount`/`gradientCount`/`shadedViewportType` and static `desc()`/`className()`.

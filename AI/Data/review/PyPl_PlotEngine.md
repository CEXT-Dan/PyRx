---
module: PyPl
class: PlotEngine
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:339
binding: PyRxCore/PyPlObject.cpp:67
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyPlObject.cpp:70 (binding side) vs PyRxCore/PyPlObject.h:39 (C++/SDK side)
  Evidence: `.def("beginDocument", ...)` at PyRxCore/PyPlObject.cpp:70 uses only `DS.ARGS({ "plotInfo:PyPl.PlotInfo", "docName:str", "plotToFile:bool", "fileName:str" })` with no `arg()` defaults, and the `.pyi` at pyrx/PyPl.pyi:346-348 likewise declares 4 parameters `(plotInfo, docName, plotToFile, fileName)`. The bound wrapper `PyPlPlotEngine::beginDocument` takes 5 parameters `(PyPlPlotInfo&, const std::string& pDocname, Adesk::Int32 nCopies, bool bPlotToFile, const std::string& pFileName)` at PyRxCore/PyPlObject.h:39 (implemented at PyRxCore/PyPlObject.cpp:108-111, forwarding `NULL, nCopies, bPlotToFile, pFileName` in that order), matching the SDK `AcPlPlotEngine::beginDocument(AcPlPlotInfo&, const ACHAR*, void* = NULL, Adesk::Int32 nCopies = 1, bool bPlotToFile = false, const ACHAR* = NULL)` at M:\Dev\ArxSdk\ARX2027\inc\AcPlPlotEngine.h:66-71. A call per the `.pyi`/`DS.ARGS` passes a `bool` into `nCopies` and a `str` into `bPlotToFile`, and a 5-argument call per the C++ signature contradicts the `.pyi`; neither form is callable as documented.
  Proposed fix: Insert `"nCopies:int"` between `docName` and `plotToFile` in the `DS.ARGS` at PyRxCore/PyPlObject.cpp:70, add `arg("nCopies") = 1` and `arg("bPlotToFile") = false` (matching the SDK defaults), regenerate the `.pyi`, or remove `nCopies` from the wrapper and hard-code `1` in PyRxCore/PyPlObject.cpp:110.
- [INFO] TEST_GAP — PyRxCore/PyPlObject.cpp:67 (binding side) vs AI/Data/classes_without_tests.json:2248 (C++/SDK side)
  Evidence: No test covers this class; AI/Data/classes_without_tests.json:2247-2249 lists `PyPl` / `PlotEngine`, while the binding chain is at PyRxCore/PyPlObject.cpp:67-79.
  Proposed fix: Add a CAD test exercising the plot lifecycle, including `beginDocument` with the corrected argument order; context only, not a defect by itself.

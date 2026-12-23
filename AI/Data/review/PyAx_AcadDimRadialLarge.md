---
module: PyAx
class: AcadDimRadialLarge
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3188
binding: PyRxCore/PyAcadDimension.cpp:5522
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadDimension.cpp:5599 (binding side) vs PyRxCore/PyAcadDimension.h:1124 (C++/SDK side)
  Evidence: `DS.ARGS({ "block_type:PyAx.AcDimArrowheadType" })` at PyRxCore/PyAcadDimension.cpp:5599 and `setArrowheadBlock(self, block_type: PyAx.AcDimArrowheadType, /)` at pyrx/PyAx.pyi:3252 say an enum, but the wrapper declares `void setArrowheadBlock(const std::string& val) const` at PyRxCore/PyAcadDimension.h:1124, implements it as `std::string` at PyRxCore/PyAcadDimension.cpp:6002-6005, forwards to `SetArrowheadBlock(const CString&)` at PyRxCore/PyAcadDimensionImpl.h:1073, and the SDK `put_ArrowheadBlock` takes `BSTR BlockName` at M:\Dev\ArxSdk\BRXSDK16\inc-x64\ax_bricscaddb.h:76219-76220 (matching the `str` getter at pyrx/PyAx.pyi:3211). The `DS.ARGS` entry is a copy of the neighbouring `setArrowheadType` entry at PyRxCore/PyAcadDimension.cpp:5596.
  Proposed fix: Change the `DS.ARGS` type at PyRxCore/PyAcadDimension.cpp:5599 to `block_name:str` (as in `AcadDimRadial` at PyRxCore/PyAcadDimension.cpp:3662) and the `.pyi` parameter at pyrx/PyAx.pyi:3252 to `block_name: str`.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:5522 (binding side) vs AI/Data/classes_without_tests.json:110-113 (C++/SDK side)
  Evidence: `PyAx.AcadDimRadialLarge` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:110-113 and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound getters/setters (including `setArrowheadBlock` with a `str` block name), `cast`, and `className`.

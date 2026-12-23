---
module: PyBrxCv
class: CvDbSymbolStyle
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2464
binding: PyRxCore/PyBrxCvDbLabel.cpp:324
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxCvDbLabel.cpp:500-503 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbSymbolStyle.h:69 (C++/SDK side)
  Evidence: `PyBrxCvDbSymbolStyle::asPDMODE()` at PyRxCore/PyBrxCvDbLabel.cpp:500-503 returns `impObj()->maximumSize()` instead of `impObj()->asPDMODE()`. The SDK declares `Adesk::UInt32 asPDMODE() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbSymbolStyle.h:69, while `maximumSize()` at line 66 returns `double`; the `.def` at PyRxCore/PyBrxCvDbLabel.cpp:352 and the `.pyi` `asPDMODE() -> int` at pyrx/PyBrxCv.pyi:2478 therefore expose a truncated maximum-size value rather than the PDMODE flags. The adjacent `setPDMODE` at PyRxCore/PyBrxCvDbLabel.cpp:505-508 correctly forwards to `setPDMODE`.
  Proposed fix: Change PyRxCore/PyBrxCvDbLabel.cpp:502 to `return impObj()->asPDMODE();`.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:324 (binding side) vs AI/Data/classes_without_tests.json:922-925 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbSymbolStyle` is listed in `AI/Data/classes_without_tests.json:922-925` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the constructors and representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:324-357, including `asPDMODE`/`setPDMODE`.

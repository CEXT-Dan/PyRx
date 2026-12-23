---
module: PyBrxCv
class: CvDbHAlignmentSTS
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:1329
binding: PyRxCore/PyBrxCvDbAlignments.cpp:2063
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxCvDbAlignments.cpp:2063-2072 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:976 (C++/SDK side)
  Evidence: The `.def` chain at PyRxCore/PyBrxCvDbAlignments.cpp:2063-2072 binds only `init<>`, `line`, `spiralIn`, `spiralOut`, `spiralRatio`, and the statics `className`/`desc`/`cast`, and pyrx/PyBrxCv.pyi:1329-1353 likewise has no `setSpiralRatio`; the wrapper declaration at PyRxCore/PyBrxCvDbAlignments.h:592-609 and the wrapper bodies at PyRxCore/PyBrxCvDbAlignments.cpp:2085-2135 have no `setSpiralRatio` either. The SDK declares `bool setSpiralRatio(double ratio)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:976 (same declaration in V24/V25/V26), the counterpart of the bound `spiralRatio()` getter at :972.
  Proposed fix: Add `bool setSpiralRatio(double val)` to PyBrxCvDbHAlignmentSTS (header PyRxCore/PyBrxCvDbAlignments.h:592-609), implement it as `return impObj()->setSpiralRatio(val);` in PyRxCore/PyBrxCvDbAlignments.cpp, bind it with `.def("setSpiralRatio", &PyBrxCvDbHAlignmentSTS::setSpiralRatio, DS.ARGS({ "val: float" }))` in the chain at PyRxCore/PyBrxCvDbAlignments.cpp:2063-2072, and regenerate pyrx/PyBrxCv.pyi:1329-1353 as `def setSpiralRatio(self, val: float, /) -> bool: ...`.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:822-825 (binding side) vs PyRxCore/PyBrxCvDbAlignments.cpp:2063 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbHAlignmentSTS` is listed in `AI/Data/classes_without_tests.json:822-825` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the missing `setSpiralRatio` above, the chain at PyRxCore/PyBrxCvDbAlignments.cpp:2063-2072 matches the `.pyi` slice at pyrx/PyBrxCv.pyi:1329-1353 and the header at PyRxCore/PyBrxCvDbAlignments.h:592-609, with every wrapper body forwarding to the correct SDK member: `line`/`spiralIn`/`spiralOut`/`spiralRatio` at PyRxCore/PyBrxCvDbAlignments.cpp:2085-2112 against M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:963-972, `className` returning `"BrxCvDbHAlignmentSTS"` at PyRxCore/PyBrxCvDbAlignments.cpp:2114-2117, `desc` at :2119-2122, and `cast` at :2124-2127. There are no properties, overloads, defaults, or `DS.ARGS`/`arg()` mismatches in this class's own chain.
  Proposed fix: Add a CAD test exercising `__init__`, `line`, `spiralIn`, `spiralOut`, `spiralRatio`, and the static helpers bound at PyRxCore/PyBrxCvDbAlignments.cpp:2063-2072, plus `setSpiralRatio` once it is bound.

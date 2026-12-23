---
module: PyBrxCv
class: CvDbLabelStyleBlock
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:1550
binding: PyRxCore/PyBrxCvDbLabel.cpp:1299
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxCvDbLabel.cpp:1320 (binding side) vs PyRxCore/PyBrxCvDbLabel.cpp:1430-1432 (C++/SDK side)
  Evidence: The `.def("desc", ...)` at PyRxCore/PyBrxCvDbLabel.cpp:1320 binds `PyBrxCvDbLabelStyleBlock::desc`, but the wrapper body at PyRxCore/PyBrxCvDbLabel.cpp:1432 returns `PyRxClass{ BrxCvDbLabelStyleArrow::desc(), false }` — a copy-paste of the sibling `PyBrxCvDbLabelStyleArrow::desc` at PyRxCore/PyBrxCvDbLabel.cpp:1278-1280. The SDK class `BrxCvDbLabelStyleBlock` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleBlock.h:9,26 provides its own `desc()` via `ACDB_DECLARE_MEMBERS`, so `CvDbLabelStyleBlock.desc()` returns the Arrow class instead of the Block class.
  Proposed fix: Change PyRxCore/PyBrxCvDbLabel.cpp:1432 to `return PyRxClass{ BrxCvDbLabelStyleBlock::desc(), false };`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.h:330,334 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleBlock.h:35,40 (C++/SDK side)
  Evidence: The `heightExprIndex()` and `angleExprIndex()` getters are declared as returning `Adesk::UInt32` in PyRxCore/PyBrxCvDbLabel.h:330,334 and implemented as `Adesk::UInt32` in PyRxCore/PyBrxCvDbLabel.cpp:1355,1375, while the SDK declares both as returning `Adesk::Int32` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleBlock.h:35,40. The `.pyi` (`int` at pyrx/PyBrxCv.pyi:1554,1576) and `DS.ARGS` hide the signedness drift, but a negative SDK value would be reinterpreted as a large unsigned value.
  Proposed fix: Change both getter return types in PyRxCore/PyBrxCvDbLabel.h:330,334 and their bodies in PyRxCore/PyBrxCvDbLabel.cpp:1355,1375 from `Adesk::UInt32` to `Adesk::Int32`, matching the SDK.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:1299 (binding side) vs AI/Data/classes_without_tests.json:838-841 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbLabelStyleBlock` is listed in `AI/Data/classes_without_tests.json:838-841` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the constructor and representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:1299-1322, including `desc()`.

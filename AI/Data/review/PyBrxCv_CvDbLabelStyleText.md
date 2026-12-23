---
module: PyBrxCv
class: CvDbLabelStyleText
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:1656
binding: PyRxCore/PyBrxCvDbLabel.cpp:1668
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.cpp:1708-1709 (binding side) vs PyRxCore/PyBrxCvDbLabel.h:452-453 (C++/SDK side)
  Evidence: The `DS.ARGS` argument spec is swapped between the getter and setter: `.def("borderLineweight", ...)` at PyRxCore/PyBrxCvDbLabel.cpp:1708 carries `DS.ARGS({ "val: PyDb.LineWeight" })` while `.def("setBorderLineweight", ...)` at PyRxCore/PyBrxCvDbLabel.cpp:1709 carries `DS.ARGS()`. The `.pyi` reproduces the swap: `borderLineweight(self, val: PyDb.LineWeight, /) -> PyDb.LineWeight` at pyrx/PyBrxCv.pyi:1666 and `setBorderLineweight(self, /) -> None` at pyrx/PyBrxCv.pyi:1693. The wrapper declarations do the opposite: `AcDb::LineWeight borderLineweight() const` takes no argument at PyRxCore/PyBrxCvDbLabel.h:452, and `void setBorderLineweight(AcDb::LineWeight lineweight) const` takes one at PyRxCore/PyBrxCvDbLabel.h:453, matching the SDK `borderLineweight()` / `setBorderLineweight(AcDb::LineWeight)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleText.h:71-72 and the bodies at PyRxCore/PyBrxCvDbLabel.cpp:1919-1927. A call made per the stub therefore fails at runtime for both methods.
  Proposed fix: Swap the two `DS.ARGS` at PyRxCore/PyBrxCvDbLabel.cpp:1708-1709 (getter `DS.ARGS()`, setter `DS.ARGS({ "val: PyDb.LineWeight" })`) and regenerate pyrx/PyBrxCv.pyi:1666 and :1693 accordingly.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.h:418-419,422-423,434-435,446-447 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleText.h:23-24,28-29,45-46,62-63 (C++/SDK side)
  Evidence: All eight `*ExprIndex` getters/setters (`textHeightExprIndex`, `textAngleExprIndex`, `textMaximumWidthExprIndex`, `borderGapExprIndex`) use `Adesk::UInt32` in the wrapper declarations and bodies (e.g. PyRxCore/PyBrxCvDbLabel.cpp:1749-1756,1769-1776,1829-1836,1889-1896), while the SDK declares all eight with `Adesk::Int32`. Negative Python values (e.g. `-1` for "no expression") are rejected by the `UInt32` conversion instead of being forwarded to the SDK; the `.pyi` `int` and `DS.ARGS({ "val: int" })` hide the signedness drift.
  Proposed fix: Change the eight wrapper signatures in PyRxCore/PyBrxCvDbLabel.h:418-419,422-423,434-435,446-447 (and their bodies in PyRxCore/PyBrxCvDbLabel.cpp) from `Adesk::UInt32` to `Adesk::Int32`, matching the SDK.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:1668 (binding side) vs AI/Data/classes_without_tests.json:850-853 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbLabelStyleText` is listed in `AI/Data/classes_without_tests.json:850-853` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the constructor and representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:1668-1716, including `borderLineweight`/`setBorderLineweight` and the `*ExprIndex` setters.

---
module: PyBrxCv
class: CvDbLabelStyleArrow
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:1507
binding: PyRxCore/PyBrxCvDbLabel.cpp:1123
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxCvDbLabel.cpp:1127-1129 (binding side) vs PyRxCore/PyBrxCvDbLabel.h:287 (C++/SDK side)
  Evidence: `.pyi` declares `def arrowHeadSizeExprIndex(self, /) -> int: ...` at pyrx/PyBrxCv.pyi:1511, the wrapper declares `Adesk::UInt32 arrowHeadSizeExprIndex() const;` at PyRxCore/PyBrxCvDbLabel.h:287 and implements it at PyRxCore/PyBrxCvDbLabel.cpp:1183-1186 forwarding to the SDK `arrowHeadSizeExprIndex()` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleArrow.h:21, but the `class_<...>` chain at PyRxCore/PyBrxCvDbLabel.cpp:1123-1150 binds only `arrowHeadSize`, `setArrowHeadSize`, and `setArrowHeadSizeExprIndex` — no `.def("arrowHeadSizeExprIndex", ...)` getter.
  Proposed fix: Add `.def("arrowHeadSizeExprIndex", &PyBrxCvDbLabelStyleArrow::arrowHeadSizeExprIndex, DS.ARGS())` to the chain at PyRxCore/PyBrxCvDbLabel.cpp:1127-1129.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.h:287-288,291-292,297-298 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleArrow.h:21-22,26-27,34-35 (C++/SDK side)
  Evidence: All six `*ExprIndex` accessors (`arrowHeadSizeExprIndex`, `setArrowHeadSizeExprIndex`, `angleExprIndex`, `setAngleExprIndex`, `lengthExprIndex`, `setLengthExprIndex`) use `Adesk::UInt32` in the wrapper declarations at PyRxCore/PyBrxCvDbLabel.h:287-288,291-292,297-298 and bodies at PyRxCore/PyBrxCvDbLabel.cpp:1183,1188,1203,1208,1233,1238, while the SDK declares all six with `Adesk::Int32`. A negative SDK value (e.g. `-1` for no expression) wraps to a large unsigned Python `int` on the getters, and negative Python values are rejected by the `UInt32` conversion on the setters instead of being forwarded. The `.pyi` return/parameter type `int` at pyrx/PyBrxCv.pyi:1511,1514,1513,1533,1534,1545 is compatible with `Int32`, as are the `DS.ARGS({ "val: int" })` doc strings at PyRxCore/PyBrxCvDbLabel.cpp:1129,1133,1139.
  Proposed fix: Change the six wrapper signatures in PyRxCore/PyBrxCvDbLabel.h:287-288,291-292,297-298 and their return/parameter types in PyRxCore/PyBrxCvDbLabel.cpp:1183,1188,1203,1208,1233,1238 from `Adesk::UInt32` to `Adesk::Int32`, matching the SDK.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:1123 (binding side) vs AI/Data/classes_without_tests.json:834-837 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbLabelStyleArrow` is listed in `AI/Data/classes_without_tests.json:834-837` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the default constructor and representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:1123-1150, including the `*ExprIndex` accessors.

---
module: PyBrxCv
class: CvDbLabelStyleLine
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:1606
binding: PyRxCore/PyBrxCvDbLabel.cpp:1453
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.h:368,374,378,388 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyleLine.h:25,33,38,52 (C++/SDK side)
  Evidence: The four index getters `endPointAnchorIndex`, `angleExprIndex`, `lengthExprIndex`, and `lengthPercentageExprIndex` are declared to return `Adesk::UInt32` at PyRxCore/PyBrxCvDbLabel.h:368,374,378,388 and implemented at PyRxCore/PyBrxCvDbLabel.cpp:1510-1513,1540-1543,1560-1563,1610-1613, while the SDK declares all four as returning `Adesk::Int32`. A negative SDK value (e.g. `-1` for no expression/anchor) wraps to a large unsigned Python `int` instead of being returned as negative. The corresponding setters already take `Adesk::Int32` at PyRxCore/PyBrxCvDbLabel.h:369,375,379,389, matching the SDK at BrxCvDbLabelStyleLine.h:26,34,39,53, and the `.pyi` return type `int` at pyrx/PyBrxCv.pyi:1610,1613,1633,1635 is compatible with `Int32`. All other wrapper bodies in PyRxCore/PyBrxCvDbLabel.cpp:1500-1653 forward the correct `impObj()` member, argument, and return, and the `class_<...>` chain at PyRxCore/PyBrxCvDbLabel.cpp:1453-1487 matches the `.pyi` slice at pyrx/PyBrxCv.pyi:1606-1654 in names and `DS.ARGS` parameter types.
  Proposed fix: Change the four getter declarations in PyRxCore/PyBrxCvDbLabel.h:368,374,378,388 and their return types in PyRxCore/PyBrxCvDbLabel.cpp:1510,1540,1560,1610 from `Adesk::UInt32` to `Adesk::Int32`.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:1453 (binding side) vs AI/Data/classes_without_tests.json:846-849 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbLabelStyleLine` is listed in `AI/Data/classes_without_tests.json:846-849` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the default constructor and representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:1453-1487, including the four `*ExprIndex` getters.

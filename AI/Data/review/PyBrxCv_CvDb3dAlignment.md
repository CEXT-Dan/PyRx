---
module: PyBrxCv
class: CvDb3dAlignment
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:536
binding: PyRxCore/PyBrxCvDbAlignments.cpp:3016
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbAlignments.cpp:3016 (binding side) vs AI/Data/classes_without_tests.json:766-769 (C++/SDK side)
  Evidence: `CvDb3dAlignment` is listed in AI/Data/classes_without_tests.json:766-769 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: the four `init<>` overloads at PyRxCore/PyBrxCvDbAlignments.cpp:3017-3020 match the constructors at PyRxCore/PyBrxCvDbAlignments.h:849-852 and the collapsed signature at pyrx/PyBrxCv.pyi:537-543; `baseHAlignment`, `vAlignment`, `length`, `getPointsArray`, `setBaseHAlignment`, and `setVAlignment` at PyRxCore/PyBrxCvDbAlignments.cpp:3021-3026 match pyrx/PyBrxCv.pyi:545, 566-570 and the wrapper declarations at PyRxCore/PyBrxCvDbAlignments.h:856-861, each wrapper calling the same-named SDK method at PyRxCore/PyBrxCvDbAlignments.cpp:3059-3090 (SDK `BrxCvDb3dAlignment` at M:\Dev\ArxSdk\BRXSDKV24_2_03\inc\BrxSpecific\civil\BrxCvDbAlignments.h:1277-1289); `className`, `desc`, `cloneFrom`, and `cast` at PyRxCore/PyBrxCvDbAlignments.cpp:3027-3030 match pyrx/PyBrxCv.pyi:547-565 and PyRxCore/PyBrxCvDbAlignments.h:863-866.
  Proposed fix: Add a CAD test exercising `CvDb3dAlignment` at PyRxCore/PyBrxCvDbAlignments.cpp:3016-3031 (e.g. `baseHAlignment`/`vAlignment`, `length`, `getPointsArray`, and `setBaseHAlignment`/`setVAlignment`).

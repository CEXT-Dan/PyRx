---
module: PyBrxCv
class: CvDbVAlignmentArc
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3537
binding: PyRxCore/PyBrxCvDbAlignments.cpp:2851
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbAlignments.cpp:2851 (binding side) vs AI/Data/classes_without_tests.json:1062-1065 (C++/SDK side)
  Evidence: `CvDbVAlignmentArc` is listed in AI/Data/classes_without_tests.json:1062-1065 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `init<>`, `radius`, `gradeIn`, `gradeOut`, `center`, `isClockwise`, `setRadius`, `setCenter`, and `setClockwise` at PyRxCore/PyBrxCvDbAlignments.cpp:2852-2860 match pyrx/PyBrxCv.pyi:3538, 3542, 3559-3565 and the wrapper declarations at PyRxCore/PyBrxCvDbAlignments.h:803-810, each wrapper forwarding to the same-named SDK method at PyRxCore/PyBrxCvDbAlignments.cpp:2877-2915 (SDK `BrxCvDbVAlignmentArc` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:1246-1265); `className`, `desc`, and `cast` at PyRxCore/PyBrxCvDbAlignments.cpp:2861-2863 match pyrx/PyBrxCv.pyi:3540-3558 and PyRxCore/PyBrxCvDbAlignments.h:812-814.
  Proposed fix: Add a CAD test exercising `CvDbVAlignmentArc` at PyRxCore/PyBrxCvDbAlignments.cpp:2851-2864 (e.g. `radius`/`gradeIn`/`gradeOut`/`center`/`isClockwise` and `setRadius`/`setCenter`/`setClockwise`).

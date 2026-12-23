---
module: PyBrxCv
class: CvDbVAlignmentParabola
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3655
binding: PyRxCore/PyBrxCvDbAlignments.cpp:2945
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbAlignments.cpp:2945 (binding side) vs AI/Data/classes_without_tests.json:1078-1081 (C++/SDK side)
  Evidence: `CvDbVAlignmentParabola` is listed in AI/Data/classes_without_tests.json:1078-1081 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyBrxCvDbAlignments.cpp:2946 matches the default constructor at PyRxCore/PyBrxCvDbAlignments.h:826 and pyrx/PyBrxCv.pyi:3656; `radius`, `gradeIn`, `gradeOut`, and `setRadius` at PyRxCore/PyBrxCvDbAlignments.cpp:2947-2950 match pyrx/PyBrxCv.pyi:3676-3679 and the wrapper declarations at PyRxCore/PyBrxCvDbAlignments.h:830-833, each wrapper forwarding to the same-named SDK method at PyRxCore/PyBrxCvDbAlignments.cpp:2967-2985 (SDK `BrxCvDbVAlignmentParabola` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:1279-1288); `className`, `desc`, and `cast` at PyRxCore/PyBrxCvDbAlignments.cpp:2951-2953 match pyrx/PyBrxCv.pyi:3659-3675 and PyRxCore/PyBrxCvDbAlignments.h:835-837.
  Proposed fix: Add a CAD test exercising `CvDbVAlignmentParabola` at PyRxCore/PyBrxCvDbAlignments.cpp:2945-2954 (e.g. `radius`/`gradeIn`/`gradeOut` and `setRadius`).

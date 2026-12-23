---
module: PyBrxCv
class: CvDbHAlignmentSCS
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:1277
binding: PyRxCore/PyBrxCvDbAlignments.cpp:1990
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbAlignments.cpp:1990 (binding side) vs AI/Data/classes_without_tests.json:814-817 (C++/SDK side)
  Evidence: `CvDbHAlignmentSCS` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:814-817 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `class_<PyBrxCvDbHAlignmentSCS, bases<PyBrxCvDbHAlignmentCurve>>("CvDbHAlignmentSCS")` with `init<>` at PyRxCore/PyBrxCvDbAlignments.cpp:1990-1991 matches `class CvDbHAlignmentSCS(PyBrxCv.CvDbHAlignmentCurve)` and `def __init__(self, /)` at pyrx/PyBrxCv.pyi:1277-1278 and the default constructor at PyRxCore/PyBrxCvDbAlignments.h:575. `arc`, `spiralIn`, and `spiralOut` at PyRxCore/PyBrxCvDbAlignments.cpp:1992-1994 match pyrx/PyBrxCv.pyi:1280, 1299-1300, the declarations at PyRxCore/PyBrxCvDbAlignments.h:578-580, and the bodies at PyRxCore/PyBrxCvDbAlignments.cpp:2011-2033, each forwarding to the same-named SDK method returning `BrxCvDbHAlignmentArcPtr` / `BrxCvDbHAlignmentSpiralPtr` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:941-947. Static `className`, `desc`, and `cast` at PyRxCore/PyBrxCvDbAlignments.cpp:1995-1997 match pyrx/PyBrxCv.pyi:1281-1284, 1286, the declarations at PyRxCore/PyBrxCvDbAlignments.h:581-583, and the bodies at PyRxCore/PyBrxCvDbAlignments.cpp:2035-2048 (`className` returns `"BrxCvDbHAlignmentSCS"`, `desc` returns `PyRxClass(BrxCvDbHAlignmentSCS::desc(), false)`, `cast` uses `PyDbObjectCast<PyBrxCvDbHAlignmentSCS>`). The SDK header declares no other Python-facing members beyond the three accessors, and `__reduce__` at pyrx/PyBrxCv.pyi:1279 is the generated stub entry, not a separate `.def`. No signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising `CvDbHAlignmentSCS` at PyRxCore/PyBrxCvDbAlignments.cpp:1990-1998 (e.g. `arc`, `spiralIn`, `spiralOut`, and the static `className`/`desc`/`cast`).

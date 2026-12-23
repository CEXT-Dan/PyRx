---
module: PyBrxCv
class: CvDbVAlignmentCurve
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3567
binding: PyRxCore/PyBrxCvDbAlignments.cpp:2723
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbAlignments.cpp:2723 (binding side) vs AI/Data/classes_without_tests.json:1066-1069 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbVAlignmentCurve` is listed in `AI/Data/classes_without_tests.json:1066-1069` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `class_<PyBrxCvDbVAlignmentCurve, bases<PyBrxCvDbVAlignmentElement>>("CvDbVAlignmentCurve", boost::python::no_init)` at PyRxCore/PyBrxCvDbAlignments.cpp:2723 matches the non-instantiable `__init__` at pyrx/PyBrxCv.pyi:3568-3572 and the base class at pyrx/PyBrxCv.pyi:3567; `startPoint`/`endPoint`/`length` at PyRxCore/PyBrxCvDbAlignments.cpp:2724-2726 match pyrx/PyBrxCv.pyi:3592-3594, the wrapper declarations at PyRxCore/PyBrxCvDbAlignments.h:758-760, the wrapper bodies at PyRxCore/PyBrxCvDbAlignments.cpp:2738-2751 forwarding unchanged to `impObj()->startPoint()`/`endPoint()`/`length()`, and the SDK declarations at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:1207-1209 (`AcGePoint2d`/`AcGePoint2d`/`double`, all `const`); static `className`/`desc`/`cast` at PyRxCore/PyBrxCvDbAlignments.cpp:2727-2729 match pyrx/PyBrxCv.pyi:3574-3577, the declarations at PyRxCore/PyBrxCvDbAlignments.h:762-764, and the bodies at PyRxCore/PyBrxCvDbAlignments.cpp:2753-2766 (`"BrxCvDbVAlignmentCurve"`, `PyRxClass(BrxCvDbVAlignmentCurve::desc(), false)`, `PyDbObjectCast<PyBrxCvDbVAlignmentCurve>(src)`). `__reduce__` at pyrx/PyBrxCv.pyi:3573 is the generated stub entry, not a separate `.def`. No signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising `startPoint`, `endPoint`, and `length` at PyRxCore/PyBrxCvDbAlignments.cpp:2724-2726 and the static `className`/`desc`/`cast` at PyRxCore/PyBrxCvDbAlignments.cpp:2727-2729.

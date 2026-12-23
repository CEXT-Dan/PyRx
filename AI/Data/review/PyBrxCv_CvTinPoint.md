---
module: PyBrxCv
class: CvTinPoint
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3960
binding: PyRxCore/PyBrxCv.cpp:23
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxCv.cpp:23 (binding side) vs AI/Data/classes_without_tests.json:1118-1121 (C++/SDK side)
  Evidence: `PyBrxCv.CvTinPoint` is listed in `AI/Data/classes_without_tests.json:1118-1121` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `class_<BrxCvTinPoint>("CvTinPoint")` at PyRxCore/PyBrxCv.cpp:23 with `init<>` at PyRxCore/PyBrxCv.cpp:24 matches `__init__(self, /)` at pyrx/PyBrxCv.pyi:3961 and the no-argument constructor `BrxCvTinPoint()` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:150; `triangleWithPoint` at PyRxCore/PyBrxCv.cpp:25 matches `triangleWithPoint(self, /) -> CvTinTriangle` at pyrx/PyBrxCv.pyi:3965 and `BrxCvTinTriangle triangleWithPoint() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:156 (return type bound as `CvTinTriangle` at PyRxCore/PyBrxCv.cpp:201); `location` at PyRxCore/PyBrxCv.cpp:26 matches `location(self, /) -> PyGe.Point3d` at pyrx/PyBrxCv.pyi:3964 and `AcGePoint3d location() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:159; `isValid` at PyRxCore/PyBrxCv.cpp:27 matches `isValid(self, /) -> bool` at pyrx/PyBrxCv.pyi:3963 and `bool isValid() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:162. All four `.def`/`init<>` entries use no-argument `DS.ARGS()` (PyRxCore/PyDocString.cpp:9-16, emitting `self` only), matching the parameterless pyi signatures; there are no overloads, defaults, properties, or wrapper bodies (the binding calls the SDK class directly, `header: null`), and `__reduce__` at pyrx/PyBrxCv.pyi:3962 is the generated stub entry, not a separate `.def`. The SDK declares no other Python-facing members. No signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising construction, `triangleWithPoint`, `location`, and `isValid` on a `CvTinPoint`.

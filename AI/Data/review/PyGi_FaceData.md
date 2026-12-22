---
module: PyGi
class: FaceData
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:420
binding: PyRxCore/PyGiParameter.cpp:98
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGiParameter.cpp:98 (binding side) vs AI/Data/classes_without_tests.json:2134-2137 (C++/SDK side)
  Evidence: `PyGi` / `FaceData` is listed in `classes_without_tests.json:2134-2137` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `bases<PyGiParameter>` at PyRxCore/PyGiParameter.cpp:98 matches the header base at PyRxCore/PyGiParameter.h:44, the `.pyi` base `PyGi.Parameter` at pyrx/PyGi.pyi:420, and the SDK `class AcGiFaceData: public AcGiParameter` at M:\Dev\ArxSdk\ARX2028\inc\acgi.h:2045; `init<>` at PyRxCore/PyGiParameter.cpp:99 matches `__init__(self, /)` at pyrx/PyGi.pyi:421 and the default constructor `new AcGiFaceData()` at PyRxCore/PyGiParameter.cpp:106-109, matching the SDK `AcGiFaceData()` at M:\Dev\ArxSdk\ARX2028\inc\acgi.h:2058; `cast` at PyRxCore/PyGiParameter.cpp:100 takes one `otherObject: PyRx.RxObject` argument (matching the `.pyi` at pyrx/PyGi.pyi:424 and the header signature at PyRxCore/PyGiParameter.h:53) and returns `PyRxCopyOnWriteObjectCast<PyGiFaceData>` at PyRxCore/PyGiParameter.cpp:126-129; `className` at PyRxCore/PyGiParameter.cpp:101 returns `"AcGiFaceData"` at PyRxCore/PyGiParameter.cpp:121-124, matching the header signature at PyRxCore/PyGiParameter.h:52 and the `.pyi` at pyrx/PyGi.pyi:426-427; `desc` at PyRxCore/PyGiParameter.cpp:102 forwards to `AcGiFaceData::desc()` at PyRxCore/PyGiParameter.cpp:116-119 (declared via `ACRX_DECLARE_MEMBERS_READWRITE_EXPIMP` at M:\Dev\ArxSdk\ARX2028\inc\acgi.h:2055), matching the header signature at PyRxCore/PyGiParameter.h:51 and the `.pyi` at pyrx/PyGi.pyi:428.
  Proposed fix: Add a CAD test exercising `FaceData()` construction and the static `cast`/`className`/`desc` bindings.

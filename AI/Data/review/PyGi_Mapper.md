---
module: PyGi
class: Mapper
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:833
binding: PyRxCore/PyGiParameter.cpp:144
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGiParameter.cpp:144 (binding side) vs AI/Data/classes_without_tests.json:2150-2153 (C++/SDK side)
  Evidence: `PyGi` / `Mapper` is listed in AI/Data/classes_without_tests.json:2150-2153 and has no entry in AI/Data/tested_classes.json. The binding itself matches across layers: `init<>` at PyRxCore/PyGiParameter.cpp:145 matches the no-argument `__init__` at pyrx/PyGi.pyi:834 and the default constructor at PyRxCore/PyGiParameter.h:65, whose body delegates to `new AcGiMapper()` at PyRxCore/PyGiParameter.cpp:152-154 (SDK default constructor at M:\Dev\ArxSdk\ARX2025\inc\acgimaterial.h:510); `bases<PyGiParameter>` at PyRxCore/PyGiParameter.cpp:144 matches the header base `PyGiParameter` at PyRxCore/PyGiParameter.h:62, the pyi base `PyGi.Parameter` at pyrx/PyGi.pyi:833, and the SDK base `AcGiParameter` at M:\Dev\ArxSdk\ARX2025\inc\acgimaterial.h:476; `cast` at PyRxCore/PyGiParameter.cpp:146 matches the pyi at pyrx/PyGi.pyi:837 and the wrapper body at PyRxCore/PyGiParameter.cpp:172-175; `className`/`desc` at PyRxCore/PyGiParameter.cpp:147-148 match the pyi at pyrx/PyGi.pyi:839-841 and the bodies at PyRxCore/PyGiParameter.cpp:162-170. Context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `Mapper()` construction and the static `cast`/`className`/`desc` bindings.

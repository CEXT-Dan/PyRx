---
module: PyAp
class: Internal
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:715
binding: PyRxCore/PyApApplication.cpp:697
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyApApplication.cpp:697 (binding side) vs AI/Data/classes_without_tests.json:23 (C++/SDK side)
  Evidence: `Internal` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:23-25 and has no entry in `tested_classes.json`; context only, not a defect by itself. No test in `tests/` exercises `roundTripStringTest` (PyRxCore/PyApApplication.cpp:700), `stringUtf8ToWcharTest` (PyRxCore/PyApApplication.cpp:702), or `exceptionTest` (PyRxCore/PyApApplication.cpp:706), although other methods are exercised in tests/test_core/test_PyDb/test_DbCore.py, tests/test_core/test_PyRx/test_utf_conversion.py, and tests/test_core/test_PyDb/test_Resbuf.py. The binding itself matches across layers: `init<>` at PyRxCore/PyApApplication.cpp:698 matches `__init__` at pyrx/PyAp.pyi:716, and every `@staticmethod` at pyrx/PyAp.pyi:719-733 matches its `.def`/`DS.SARGS` at PyRxCore/PyApApplication.cpp:699-706, its declaration at PyRxCore/PyApApplication.h:79-86, and its body at PyRxCore/PyApApplication.cpp:710-757 (e.g. `towlower`/`towupper` on the `std::wstring` from `utf8_to_wstr` at PyRxCore/RxPyString.h:72-73 and :402-414/:386-398, `::icompare` on `std::wstring` at PyRxCore/RxPyString.h:156, `AcString(const wchar_t*)` at M:\Dev\ArxSdk\ARX2026\inc\AcString.h:197, and `PyThrowBadEs(Acad::ErrorStatus::eNotAssociative)` throwing for a non-`eOk` status at PyRxCore/PyException.h:217-221 / M:\Dev\ArxSdk\ARX2026\inc\acadstrc.h:651). `__reduce__` at pyrx/PyAp.pyi:717 is not shadowed by this class's own chain.
  Proposed fix: Add a CAD test exercising `roundTripStringTest`, `stringUtf8ToWcharTest`, and `exceptionTest` (asserting the exception it raises).

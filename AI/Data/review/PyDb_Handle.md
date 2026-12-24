---
module: PyDb
class: Handle
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:17429
binding: PyRxCore/PyDbObjectId.cpp:502
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbObjectId.cpp:512 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbHandle.h:38 (C++/SDK side)
  Evidence: `.def("setHigh", &PyDbHandle::setHigh, ...)` at PyRxCore/PyDbObjectId.cpp:512 matches `setHigh(val: int)` at pyrx/PyDb.pyi:17449 and the declaration `void setHigh(Adesk::UInt32 high)` at PyRxCore/PyDbObjectId.h:145, but the body at PyRxCore/PyDbObjectId.cpp:573-575 calls `return m_hnd.setLow(high);` — a copy of the `setLow` body at PyRxCore/PyDbObjectId.cpp:568-571. The SDK declares `setHigh(Adesk::UInt32)` and `setLow(Adesk::UInt32)` as distinct members at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbHandle.h:38-39. Calling `setHigh` therefore overwrites the low word and leaves the high word unchanged.
  Proposed fix: Change PyRxCore/PyDbObjectId.cpp:575 to `return m_hnd.setHigh(high);`.
- [INFO] TEST_GAP — PyRxCore/PyDbObjectId.cpp:502 (binding side) vs AI/Data/classes_without_tests.json:1374-1377 (C++/SDK side)
  Evidence: `Handle` is listed in `AI/Data/classes_without_tests.json:1374-1377` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the `setHigh` finding above, the `class_<PyDbHandle>` chain at PyRxCore/PyDbObjectId.cpp:502-526 matches `pyrx/PyDb.pyi:17429-17454` (four `init` overloads, `isNull`/`setNull`/`low`/`high`/`setLow`/`setHigh`/`setValue`/`isOne`/`value`/`increment`/`decrement`/`toString`, `__hash__`, and the `def_pickle` `__getinitargs__`/`__reduce__`; `__str__`/`__repr__`/`__eq__`/`__ne__` at PyRxCore/PyDbObjectId.cpp:520-525 are skipped by the `.pyi` generator), the declarations at PyRxCore/PyDbObjectId.h:136-155, and the wrapper bodies at PyRxCore/PyDbObjectId.cpp:529-630 forwarding to `AcDbHandle` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbHandle.h:28-42,52,68-79, including the string constructor via `utf8_to_wstr`, `setValue` via `operator=(Adesk::UInt64)`, and `value()` via `operator Adesk::UInt64()`.
  Proposed fix: Add a CAD test covering construction (default, `low`/`high`, string, integer), `low`/`high`/`setLow`/`setHigh`/`setValue`, `isNull`/`setNull`/`isOne`, `increment`/`decrement`, `toString`/`value`, equality, hash, and pickle round-trip.

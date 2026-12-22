---
module: PyPl
class: DSDEntry
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:204
binding: PyRxCore/PyPlObject.cpp:681
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyPlObject.cpp:688 (binding side) vs PyRxCore/PyPlObject.cpp:771 (C++/SDK side)
  Evidence: pyi says `setTitle(val: str)` at pyrx/PyPl.pyi:235 and `.def` binds `setTitle` at PyRxCore/PyPlObject.cpp:688; C++ wrapper `PyPlDSDEntry::setTitle` calls `impObj()->setLayout(...)` at PyRxCore/PyPlObject.cpp:771 instead of `setTitle`, while the SDK declares `setTitle(const ACHAR* pTitle)` at M:\Dev\ArxSdk\ARX2028\inc\AcPlDSDEntry.h:64 (and `setLayout` separately at line 61).
  Proposed fix: Change PyRxCore/PyPlObject.cpp:771 to `impObj()->setTitle(utf8_to_wstr(pTitle).c_str());`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyPlObject.cpp:699 (binding side) vs PyRxCore/PyPlObject.cpp:834 (C++/SDK side)
  Evidence: pyi says `setTraceSession(val: str)` at pyrx/PyPl.pyi:236 and `.def` binds `setTraceSession` at PyRxCore/PyPlObject.cpp:699; C++ wrapper `PyPlDSDEntry::setTraceSession` calls `impObj()->setNPSSourceDWG(...)` at PyRxCore/PyPlObject.cpp:834 instead of `setTraceSession`, while the SDK declares `setTraceSession(const ACHAR* pTraceSession)` at M:\Dev\ArxSdk\ARX2028\inc\AcPlDSDEntry.h:81 (and `setNPSSourceDWG` separately at line 70).
  Proposed fix: Change PyRxCore/PyPlObject.cpp:834 to `impObj()->setTraceSession(utf8_to_wstr(pTraceSession).c_str());`.
- [INFO] TEST_GAP — PyRxCore/PyPlObject.cpp:681 (binding side) vs AI/Data/classes_without_tests.json:2227 (C++/SDK side)
  Evidence: No test covers this class; AI/Data/classes_without_tests.json:2227-2228 lists `PyPl` / `DSDEntry`, while the binding chain is at PyRxCore/PyPlObject.cpp:681.
  Proposed fix: Add a CAD test exercising the getters/setters, including `setTitle` and `setTraceSession`; context only, not a defect by itself.

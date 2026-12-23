---
module: PyBrxCv
class: CvDbStringLineManager
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2158
binding: PyRxCore/PyBrxCvObject.cpp:796
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxCvObject.cpp:968 vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStringLine.h:115
  Evidence: .def at PyRxCore/PyBrxCvObject.cpp:822 binds `desc` to `PyBrxCvDbStringLineManager::desc`, and the pyi at pyrx/PyBrxCv.pyi:2179 declares `CvDbStringLineManager.desc() -> PyRx.RxClass`; the wrapper body at PyRxCore/PyBrxCvObject.cpp:966-969 returns `BrxCvDbStringLine::desc()` (the sibling class declared at BrxCvDbStringLine.h:23 with `ACDB_DECLARE_MEMBERS` at BrxCvDbStringLine.h:41), not `BrxCvDbStringLineManager::desc()` for the manager declared at BrxCvDbStringLine.h:112 with `ACDB_DECLARE_MEMBERS` at BrxCvDbStringLine.h:115. The same wrapper's `cloneFrom` at PyRxCore/PyBrxCvObject.cpp:973 correctly uses `BrxCvDbStringLineManager::desc()`.
  Proposed fix: Change PyRxCore/PyBrxCvObject.cpp:968 to `return PyRxClass(BrxCvDbStringLineManager::desc(), false);`

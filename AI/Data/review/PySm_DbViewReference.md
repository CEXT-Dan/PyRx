---
module: PySm
class: DbViewReference
verdict: FINDINGS
pyi: pyrx/PySm.pyi:116
binding: PyRxCore/PySmSheetSetMgr.cpp:675
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PySmSheetSetMgr.cpp:702 vs PyRxCore/PySmSheetSetMgrImpl.cpp:392
  Evidence: pyi says `className() -> str` (pyrx/PySm.pyi:122) and `.def` binds `PySmAcDbViewReference::className` (PyRxCore/PySmSheetSetMgr.cpp:678), but the body returns `"AcSmAcDbLayoutReference"` (PyRxCore/PySmSheetSetMgr.cpp:704), identical to `PySmAcDbLayoutReference::className()` (PyRxCore/PySmSheetSetMgr.cpp:657-660). The wrapper impl for this class creates a distinct `CLSID_AcSmAcDbViewReference` instance (PyRxCore/PySmSheetSetMgrImpl.cpp:392) via `IAcSmAcDbViewReference` (PyRxCore/PySmSheetSetMgrImpl.h:184).
  Proposed fix: Return `"AcSmAcDbViewReference"` from `PySmAcDbViewReference::className()` in PyRxCore/PySmSheetSetMgr.cpp:704.

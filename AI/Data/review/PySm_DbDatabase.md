---
module: PySm
class: DbDatabase
verdict: FINDINGS
pyi: pyrx/PySm.pyi:84
binding: PyRxCore/PySmSheetSetMgr.cpp:126
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:126 (binding side) vs AI/Data/classes_without_tests.json:2314-2317 (C++/SDK side)
  Evidence: `DbDatabase` is listed in `AI/Data/classes_without_tests.json:2314-2317` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PySmSheetSetMgr.cpp:126 matches the non-instantiable `__init__` at pyrx/PySm.pyi:85-89; `getAcDbDatabase` at PyRxCore/PySmSheetSetMgr.cpp:127 matches pyrx/PySm.pyi:93 and the declaration `PyDbDatabase getAcDbDatabase() const` at PyRxCore/PySmSheetSetMgr.h:111, with `DS.ARGS()` (no parameters) appropriate for the parameterless method; `className` at PyRxCore/PySmSheetSetMgr.cpp:128 is static and matches the static declaration at PyRxCore/PySmSheetSetMgr.h:112 and pyrx/PySm.pyi:92. The wrapper body at PyRxCore/PySmSheetSetMgr.cpp:143-146 returns `PyDbDatabase(impObj()->GetAcDbDatabase())` — `PyDbDatabase(AcDbDatabase*)` at PyRxCore/PyDbDatabase.h:33 — forwarding via `PySmAcDbDatabaseImpl::GetAcDbDatabase` (PyRxCore/PySmSheetSetMgrImpl.h:89, PyRxCore/PySmSheetSetMgrImpl.cpp:146-151) to the SDK `IAcSmAcDbDatabase::GetAcDbDatabase(void **ppAcDbDatabase)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:4373-4374; `className` returns `"AcSmAcDbDatabase"` at PyRxCore/PySmSheetSetMgr.cpp:148-151. No signature, default, overload, property, or copy-paste mismatch was found (`__reduce__` at pyrx/PySm.pyi:90 is the generated stub entry, not a separate `.def`).
  Proposed fix: Add a CAD test exercising `getAcDbDatabase` and `className` at PyRxCore/PySmSheetSetMgr.cpp:127-128.

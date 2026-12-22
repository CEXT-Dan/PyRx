---
module: PySm
class: Persist
verdict: FINDINGS
pyi: pyrx/PySm.pyi:171
binding: PyRxCore/PySmSheetSetMgr.cpp:30
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PySm.pyi:185 vs PyRxCore/PySmSheetSetMgr.h:91
  Evidence: pyi says `def getObjectId(self, /) -> object` at pyrx/PySm.pyi:185; the `.def` binds `&PySmPersist::getObjectId` at PyRxCore/PySmSheetSetMgr.cpp:37; C++ declares `PySmObjectId getObjectId() const` at PyRxCore/PySmSheetSetMgr.h:91 and the body returns `PySmObjectId(impObj()->GetObjectId())` at PyRxCore/PySmSheetSetMgr.cpp:86-89, via `PySmObjectIdImpl` from `IAcSmObjectId **` at PyRxCore/PySmSheetSetMgrImpl.cpp:101-106 and SDK `GetObjectId(IAcSmObjectId **ppId)` at M:\Dev\ArxSdk\BRXSDK22\inc-x64\ax_bricscadsm.h:955-956. Root cause: `pyrx/PySm.pyi` has no `class ObjectId` (binding `makePySmObjectIdWrapper` is defined at PyRxCore/PySmSheetSetMgr.cpp:163 but never called from PyRxCore/PyAcSm.cpp:12-40), so stub generation fell back to `object`.
  Proposed fix: Call `makePySmObjectIdWrapper()` in PyRxCore/PyAcSm.cpp and regenerate pyrx/PySm.pyi so `getObjectId` is annotated `-> PySm.ObjectId`; do not hand-edit the generated stub alone.
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:30 vs AI/Data/classes_without_tests.json:2342-2345
  Evidence: `PySm.Persist` is listed in AI/Data/classes_without_tests.json:2342-2345, and the only PySm class in AI/Data/tested_classes.json is `SheetSet` at AI/Data/tested_classes.json:602-607. Context only, not a defect by itself; the remaining bindings were verified: all 11 `.def`s at PyRxCore/PySmSheetSetMgr.cpp:31-41 match the declarations at PyRxCore/PySmSheetSetMgr.h:85-96 and the `IAcSmPersist` methods at M:\Dev\ArxSdk\BRXSDK22\inc-x64\ax_bricscadsm.h:931-958 (including `no_init` at PyRxCore/PySmSheetSetMgr.cpp:30 matching the raising `__init__` at pyrx/PySm.pyi:172-176).
  Proposed fix: Add a CAD test exercising `Persist` methods (e.g. via a derived object), particularly `getObjectId`, `getDatabase`, `getOwner`/`setOwner`, and `initNew`.

---
module: PySm
class: SmDatabase
verdict: FINDINGS
pyi: pyrx/PySm.pyi:402
binding: PyRxCore/PySmSheetSetMgr.cpp:2336
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:2336 (binding side) vs AI/Data/classes_without_tests.json:2390-2393 (C++/SDK side)
  Evidence: `PySm.SmDatabase` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2390-2393 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` and all `.def`s at PyRxCore/PySmSheetSetMgr.cpp:2337-2349 match pyrx/PySm.pyi:403-418 and the declarations at PyRxCore/PySmSheetSetMgr.h:750-761, with `DS.ARGS` parameter names/types (`filename: str`, `commit: bool`, `otherObject: PySm.Persist`) matching the `.pyi`; static `cast`/`className` at PyRxCore/PySmSheetSetMgr.cpp:2348-2349 match pyrx/PySm.pyi:405-408 and PyRxCore/PySmSheetSetMgr.h:760-761. Wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:2377-2442 use the correct receivers/members (`LoadFromFile`/`GetFileName`/`SetFileName`/`GetTemplateDstFileName`/`GetSheetSet`/`GetLockStatus`/`GetLockOwnerInfo`/`LockDb`/`UnlockDb`/`GetEnumerator`, `PySmObjectCast<PySmDatabase>`, returning `"AcSmDatabase"`), and the Impl bodies at PyRxCore/PySmSheetSetMgrImpl.cpp:1986-2053 call the matching SDK `IAcSmDatabase` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:4510-4550 (including `GetLockOwnerInfo` user-then-machine order and `UnlockDb(impObj(), commit)`). The `LockStatus` enum values at PyRxCore/PySmSheetSetMgr.cpp:2352-2359 match `SmLockStatus` at PyRxCore/PySmSheetSetMgr.h:58-66 and SDK `AcSmLockStatus` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:976-981. No signature, default, overload, property, or copy-paste mismatch was found; `__reduce__` at pyrx/PySm.pyi:404 is the generated stub entry, not a separate `.def`.
  Proposed fix: Add a CAD test exercising `loadFromFile`, `getFileName`/`setFileName`, `getTemplateDstFileName`, `getSheetSet`, `getLockStatus`, `getLockOwnerInfo`, `lockDb`, `unlockDb`, `getPersistObjects`, `cast`, and `className` at PyRxCore/PySmSheetSetMgr.cpp:2336-2350.

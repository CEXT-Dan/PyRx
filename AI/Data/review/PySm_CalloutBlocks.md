---
module: PySm
class: CalloutBlocks
verdict: FINDINGS
pyi: pyrx/PySm.pyi:23
binding: PyRxCore/PySmSheetSetMgr.cpp:1828
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:1828 (binding side) vs AI/Data/classes_without_tests.json:2294-2297 (C++/SDK side)
  Evidence: `CalloutBlocks` is listed in AI/Data/classes_without_tests.json:2294-2297 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `add`/`remove`/`getDbBlockRecordReferences`/`cast`/`className` at pyrx/PySm.pyi:26-31 match the `.def` chain at PyRxCore/PySmSheetSetMgr.cpp:1830-1834, the declarations at PyRxCore/PySmSheetSetMgr.h:622-627, and the wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:1853-1881, which forward via PyRxCore/PySmSheetSetMgrImpl.cpp:1482-1501 to the SDK `IAcSmCalloutBlocks::Add`/`Remove`/`GetEnumerator` at M:\Dev\ArxSdk\BRXSDK_PYRX_V24_2_03\inc64\ax_bricscadsm.h:7645-7652; no signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising `add`, `remove`, and `getDbBlockRecordReferences` at PyRxCore/PySmSheetSetMgr.cpp:1830-1832.

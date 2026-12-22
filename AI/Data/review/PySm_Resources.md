---
module: PySm
class: Resources
verdict: FINDINGS
pyi: pyrx/PySm.pyi:272
binding: PyRxCore/PySmSheetSetMgr.cpp:1624
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:1624 (binding side) vs AI/Data/classes_without_tests.json:2362-2365 (C++/SDK side)
  Evidence: `Resources` is listed in `AI/Data/classes_without_tests.json:2362-2365` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PySmSheetSetMgr.cpp:1625 matches `__init__(self, /)` at pyrx/PySm.pyi:273, and `__reduce__` at pyrx/PySm.pyi:274 is the generated stub entry, not a separate `.def`. `add`/`remove` (PyRxCore/PySmSheetSetMgr.cpp:1626-1627, `DS.ARGS({ "val: PySm.FileReference" })`) match pyrx/PySm.pyi:275,281 and the declarations at PyRxCore/PySmSheetSetMgr.h:559-560, with wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:1649-1657 forwarding via PyRxCore/PySmSheetSetMgrImpl.cpp:1180-1188 to the SDK `IAcSmResources::Add`/`Remove(IAcSmFileReference*)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:11074-11078. `getFileReferences` (PyRxCore/PySmSheetSetMgr.cpp:1628, `DS.ARGS()`) matches pyrx/PySm.pyi:280 (`-> list[PySm.FileReference]`) and PyRxCore/PySmSheetSetMgr.h:561; its body at PyRxCore/PySmSheetSetMgr.cpp:1659-1667 wraps each entry from `PySmResourcesImpl::GetFileReferences()` (PyRxCore/PySmSheetSetMgrImpl.cpp:1190-1199), which enumerates via the SDK `IAcSmResources::GetEnumerator(IAcSmEnumFileReference**)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:11080-11081. Static `cast` (PyRxCore/PySmSheetSetMgr.cpp:1629, `DS.SARGS({ "otherObject: PySm.Persist" })`) matches pyrx/PySm.pyi:276-277 and PyRxCore/PySmSheetSetMgr.h:563, and static `className` (PyRxCore/PySmSheetSetMgr.cpp:1630) matches pyrx/PySm.pyi:278-279, PyRxCore/PySmSheetSetMgr.h:564, returning `"AcSmResources"` at PyRxCore/PySmSheetSetMgr.cpp:1674-1677. No signature, default, overload, property, or copy-paste mismatch was found in this class's own chain.
  Proposed fix: Add a CAD test exercising `add`/`remove`, `getFileReferences`, `cast`, and `className` at PyRxCore/PySmSheetSetMgr.cpp:1626-1630.

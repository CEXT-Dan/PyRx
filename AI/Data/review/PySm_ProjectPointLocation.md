---
module: PySm
class: ProjectPointLocation
verdict: FINDINGS
pyi: pyrx/PySm.pyi:200
binding: PyRxCore/PySmSheetSetMgr.cpp:765
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:765 (binding side) vs AI/Data/classes_without_tests.json:2351 (C++/SDK side)
  Evidence: `PySm.ProjectPointLocation` is listed in `AI/Data/classes_without_tests.json:2351-2353` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` and the `get`/`set` pairs for URL, Folder, Username, Password, and ResourceType, plus static `cast`/`className`, at PyRxCore/PySmSheetSetMgr.cpp:765-779 match `pyrx/PySm.pyi:200-216` and the declarations at PyRxCore/PySmSheetSetMgr.h:316-328, with `DS.ARGS` parameter names/types (`val: str`, `val: int`, `otherObject: PySm.Persist`) matching the `.pyi`; `__reduce__` at pyrx/PySm.pyi:202 is the generated stub entry, not a separate `.def`. Wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:797-855 use the correct receivers/members (`GetURL`/`SetURL`, `GetFolder`/`SetFolder`, `GetUsername`/`SetUsername`, `GetPassword`/`SetPassword`, `GetResourceType`/`SetResourceType`, `PySmObjectCast<PySmProjectPointLocation>`, returning `"AcSmProjectPointLocation"`), and the Impl bodies at PyRxCore/PySmSheetSetMgrImpl.cpp:653-724 call the matching SDK methods `IAcSmProjectPointLocation::GetURL`/`SetURL`/`GetFolder`/`SetFolder`/`GetUsername`/`SetUsername`/`GetPassword`/`SetPassword` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:12071-12093 and `IAcSmProjectPointLocation2::GetResourceType`/`SetResourceType` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:4983-4987, using `impObj2()` under the `_BRXTARGET240` guard at PyRxCore/PySmSheetSetMgrImpl.cpp:705-724. No signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising `getURL`/`setURL`, `getFolder`/`setFolder`, `getUsername`/`setUsername`, `getPassword`/`setPassword`, `getResourceType`/`setResourceType`, `cast`, and `className` at PyRxCore/PySmSheetSetMgr.cpp:765-779.

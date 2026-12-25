---
module: PySm
class: ViewCategory
verdict: FINDINGS
pyi: pyrx/PySm.pyi:462
binding: PyRxCore/PySmSheetSetMgr.cpp:1692
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:1692 (binding side) vs AI/Data/classes_without_tests.json:2402-2405 (C++/SDK side)
  Evidence: `ViewCategory` is listed in AI/Data/classes_without_tests.json:2402-2405 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `__init__`, `getSheetViews`, `getCalloutBlocks`, `cast`, and `className` at pyrx/PySm.pyi:463-470 match the `.def` chain at PyRxCore/PySmSheetSetMgr.cpp:1693-1697, the declarations at PyRxCore/PySmSheetSetMgr.h:575-584, and the wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:1701-1739, which forward via PyRxCore/PySmSheetSetMgrImpl.cpp:1222-1238 to the SDK `IAcSmViewCategory::GetSheetViewEnumerator`/`GetCalloutBlocks` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:13193-13197; `cast` correctly uses `PySmObjectCast<PySmViewCategory>` and `className` correctly returns `"AcSmViewCategory"`; no signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising `getSheetViews`, `getCalloutBlocks`, `cast`, and `className` at PyRxCore/PySmSheetSetMgr.cpp:1694-1697.

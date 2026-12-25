---
module: PySm
class: Subset
verdict: FINDINGS
pyi: pyrx/PySm.pyi:420
binding: PyRxCore/PySmSheetSetMgr.cpp:1896
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PySmSheetSetMgr.cpp:1906 (binding side) vs PyRxCore/PySmSheetSetMgrImpl.cpp:1580-1583 (C++/SDK side)
  Evidence: pyi declares `insertComponentFirst(self, newSheet: PySm.Component, /)` at pyrx/PySm.pyi:441 and the `.def` at PyRxCore/PySmSheetSetMgr.cpp:1906 binds `PySmSubset::insertComponentFirst` (PyRxCore/PySmSheetSetMgr.cpp:1981-1984), but the SDK has no `InsertComponentFirst`: `IAcSmSubset` only offers `InsertComponent(newSheet, beforeComp)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:1726-1728 (the ODA equivalent defaults `beforeComp = 0` with no documented first-position semantics at M:\Dev\ArxSdk\TxSdk_Bcad_V26_2_03\Include\Sm\SmSubset.h:75). The Impl emulates "first" by passing `nullptr` as `beforeComp` at PyRxCore/PySmSheetSetMgrImpl.cpp:1582, yet the only SDK sample use of `InsertComponent(..., NULL)` is to add a newly created/imported sheet, with no claim of first position (M:\Dev\ArxSdk\ARX2005\samples\misc\SheetSet\SS.cpp:483). `nullptr` is therefore unverified as a first-position sentinel and conventionally reads as the default/append case, so the new sheet may be inserted at the end instead of first; the sample caller at PySamples/testSheetSet.py:214,219 asserts no order.
  Proposed fix: Obtain the first existing component (via `GetSheetEnumerator`/`getSheets`) and call `InsertComponent(newSheet, firstComponent)`; if the host instead confirms `beforeComp == nullptr` means first, document that at PyRxCore/PySmSheetSetMgrImpl.cpp:1582 and add a CAD test asserting `getSheets()[0]` is the inserted sheet.
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:1896 (binding side) vs AI/Data/classes_without_tests.json:2394-2397 (C++/SDK side)
  Evidence: `PySm.Subset` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2394-2397 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself otherwise matches across layers: all 20 methods plus `init<>` at PyRxCore/PySmSheetSetMgr.cpp:1897-1917 match the pyi at pyrx/PySm.pyi:421-447, the declarations at PyRxCore/PySmSheetSetMgr.h:643-662, the wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:1936-2039, and the Impl/SDK calls at PyRxCore/PySmSheetSetMgrImpl.cpp:1524-1644 vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:1700-1753 and :6589-6593.
  Proposed fix: Add a CAD test exercising the Subset getters/setters, `addNewSheet`/`createSubset`, `insertComponent*`, `importSheet`, `removeSheet`/`removeSubset`, and static `cast`/`className`.

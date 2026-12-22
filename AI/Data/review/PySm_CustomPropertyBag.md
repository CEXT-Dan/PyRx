---
module: PySm
class: CustomPropertyBag
verdict: FINDINGS
pyi: pyrx/PySm.pyi:51
binding: PyRxCore/PySmSheetSetMgr.cpp:335
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:335 (binding side) vs AI/Data/classes_without_tests.json:2302-2305 (C++/SDK side)
  Evidence: `CustomPropertyBag` is listed in AI/Data/classes_without_tests.json:2302-2305 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `hasProperty`/`getProperty`/`setProperty`/`getProperties`/`getPropertyValues`/`cast`/`className` at pyrx/PySm.pyi:58-62 match the `.def` chain at PyRxCore/PySmSheetSetMgr.cpp:337-343 (with `DS.ARGS` arg names `prop`/`val`/`otherObject`), the declarations at PyRxCore/PySmSheetSetMgr.h:175-181, and the wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:362-408, which forward via PyRxCore/PySmSheetSetMgrImpl.cpp:536-581 to the SDK `IAcSmCustomPropertyBag::GetProperty`/`SetProperty`/`GetPropertyEnumerator` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:7709-7718 and `IAcSmEnumProperty::Next` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:7569-7571; no signature, default, overload, property, or copy-paste mismatch was found (`__reduce__` at pyrx/PySm.pyi:53 is inherited from the `PySm.Persist` base, not this class's own chain).
  Proposed fix: Add a CAD test exercising `hasProperty`, `getProperty`, `setProperty`, `getProperties`, and `getPropertyValues` at PyRxCore/PySmSheetSetMgr.cpp:337-341.

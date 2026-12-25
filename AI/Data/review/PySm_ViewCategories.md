---
module: PySm
class: ViewCategories
verdict: FINDINGS
pyi: pyrx/PySm.pyi:450
binding: PyRxCore/PySmSheetSetMgr.cpp:1754
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:1754 (binding side) vs AI/Data/classes_without_tests.json:2398-2401 (C++/SDK side)
  Evidence: `ViewCategories` is listed in AI/Data/classes_without_tests.json:2398-2401 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `init<>`, `getViewCategories`, `createViewCategory`, `removeViewCategory`, `getDefaultViewCategory`, static `cast`, and static `className` at PyRxCore/PySmSheetSetMgr.cpp:1755-1761 match pyrx/PySm.pyi:451-460 and the declarations at PyRxCore/PySmSheetSetMgr.h:600-606, with `DS.ARGS`/`DS.SARGS` parameter names and types (`name`/`desc`/`id: str`, `val: PySm.ViewCategory`, `otherObject: PySm.Persist`) matching the `.pyi`; `__reduce__` at pyrx/PySm.pyi:452 is the generated stub entry, not a separate `.def`. Wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:1780-1813 forward via PyRxCore/PySmSheetSetMgrImpl.cpp:1261-1292 to the SDK `IAcSmViewCategories::GetEnumerator`/`CreateViewCategory`/`RemoveViewCategory`/`GetDefaultViewCategory` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:2995-3008, preserving argument order `name, desc, id` and returning `PySmViewCategory`/`boost::python::list`; `cast` correctly uses `PySmObjectCast<PySmViewCategories>` and `className` correctly returns `"AcSmViewCategories"`. No signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising `createViewCategory`, `getViewCategories`, `removeViewCategory`, `getDefaultViewCategory`, `cast`, and `className` at PyRxCore/PySmSheetSetMgr.cpp:1756-1761.

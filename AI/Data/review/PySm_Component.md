---
module: PySm
class: Component
verdict: FINDINGS
pyi: pyrx/PySm.pyi:34
binding: PyRxCore/PySmSheetSetMgr.cpp:1185
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:1185 (binding side) vs AI/Data/classes_without_tests.json:2295-2300 (C++/SDK side)
  Evidence: `PySm.Component` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2295-2300; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PySmSheetSetMgr.cpp:1185 matches the non-instantiable `__init__` at pyrx/PySm.pyi:35-39; `getName`/`setName`/`getDesc`/`setDesc`/`getCustomPropertyBag` at PyRxCore/PySmSheetSetMgr.cpp:1186-1190 match pyrx/PySm.pyi:45-49 and the declarations at PyRxCore/PySmSheetSetMgr.h:425-429, with `DS.ARGS({ "name: str" })` / `DS.ARGS({ "desc: str" })` at PyRxCore/PySmSheetSetMgr.cpp:1187,1189 matching the pyi parameter names/types; `cast` and `className` at PyRxCore/PySmSheetSetMgr.cpp:1191-1192 are static and match pyrx/PySm.pyi:41-44 and PyRxCore/PySmSheetSetMgr.h:431-432. Wrapper bodies at PyRxCore/PySmSheetSetMgr.cpp:1206-1239 use the correct receivers/members (`GetName`/`SetName`/`GetDesc`/`SetDesc`/`GetCustomPropertyBag`, `PySmObjectCast<PySmComponent>`, returning `"AcSmComponent"`), and the Impl bodies at PyRxCore/PySmSheetSetMgrImpl.cpp:1038-1069 call the matching SDK `IAcSmComponent` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:1439-1452.
  Proposed fix: Add a CAD test exercising `getName`/`setName`, `getDesc`/`setDesc`, `getCustomPropertyBag`, `cast`, and `className`.

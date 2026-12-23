---
module: PyAx
class: AcadPreferencesFiles
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5002
binding: PyRxCore/PyAcadObject.cpp:1172
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:1172 (binding side) vs AI/Data/classes_without_tests.json:254-257 (test inventory side)
  Evidence: `AcadPreferencesFiles` is listed in AI/Data/classes_without_tests.json:254-257 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: all 73 `.def` bindings at PyRxCore/PyAcadObject.cpp:1173-1245 match the 73 non-dunder methods at pyrx/PyAx.pyi:5009-5082 as a set (including `className` as a staticmethod at PyRxCore/PyAcadObject.cpp:1245 vs pyrx/PyAx.pyi:5014), with `DS.ARGS` names/types (`val:str`, and `projectName:str`/`projectFilePath:str` at PyRxCore/PyAcadObject.cpp:1221-1222) agreeing with the `PyAcadPreferencesFiles` declarations at PyRxCore/PyAcadObject.h:310-382 and the wrapper bodies at PyRxCore/PyAcadObject.cpp:1254-1617. Each wrapper forwards to the identically-named `PyIAcadPreferencesFilesImpl` accessor (PyRxCore/PyAcadObjectImpl.h:258-329), whose bodies call the matching SDK `put_*`/`get_*` (and `SetProjectFilePath`/`GetProjectFilePath`, argument order preserved) on `IAcadPreferencesFiles` at PyRxCore/PyAcadObjectImpl.cpp:1559-2081, declared in M:\Dev\ArxSdk\ARX2025\inc-x64\acadi.h:114570-114794; `configFile` and `licenseServer` are correctly read-only, matching SDK getters only. No signature, default, overload, property, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising representative getters/setters (e.g. `supportPath`/`setSupportPath` and `projectFilePath`/`setProjectFilePath`) at PyRxCore/PyAcadObject.cpp:1173-1245.

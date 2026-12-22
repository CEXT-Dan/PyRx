---
module: PyBrxBim
class: IfcProjectData
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:3113
binding: PyRxCore/PyBrxBimImportExport.cpp:592
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxBimImportExport.cpp:592 (binding side) vs AI/Data/classes_without_tests.json:722-725 (C++/SDK side)
  Evidence: `IfcProjectData` is listed in `AI/Data/classes_without_tests.json:722-725` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding otherwise matches across layers: the `class_<PyBimIfcProjectData>` chain at PyRxCore/PyBrxBimImportExport.cpp:592-649 binds `init<>` and 27 getters plus 27 setters (including the preserved `setSitelongitude` spelling at PyRxCore/PyBrxBimImportExport.cpp:623, pyrx/PyBrxBim.pyi:3171, and PyRxCore/PyBrxBimImportExport.h:237) and static `className`, matching the `.pyi` slice at pyrx/PyBrxBim.pyi:3113-3171 and the declarations at PyRxCore/PyBrxBimImportExport.h:202-262. The wrapper bodies at PyRxCore/PyBrxBimImportExport.cpp:652-930 each forward with the correct receiver, argument, and return type (`std::string`/`double`/`void`) to the corresponding `project`/`author`/`application`/`site` fields of `BimApi::BimIfcProjectData` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\IfcExportReactor.h:36-68, including the SDK's `adressLines` spelling at PyRxCore/PyBrxBimImportExport.cpp:887-895; `DS.ARGS` types (`str` vs `float`) match the `.pyi` setter types, and the C++-only copy constructor at PyRxCore/PyBrxBimImportExport.h:206 is used internally by the reactor, not bound to Python.
  Proposed fix: Add a CAD test exercising `IfcProjectData()` construction, round-trips for all 27 getters/setters, and static `className` at PyRxCore/PyBrxBimImportExport.cpp:592-649.

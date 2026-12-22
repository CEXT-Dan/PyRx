---
module: PyBrxBim
class: IfcEnumValue
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:2800
binding: PyRxCore/PyBrxIFC.cpp:491
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:491 (binding side) vs AI/Data/classes_without_tests.json:674-677 (C++/SDK side)
  Evidence: `IfcEnumValue` is listed in AI/Data/classes_without_tests.json:674-677 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyIfcEnumValue>("IfcEnumValue", no_init)` chain at PyRxCore/PyBrxIFC.cpp:491-495 matches pyrx/PyBrxBim.pyi:2800-2810 (`__init__` raising / `no_init`, generated `__reduce__`, static `className`, `getValue`, `setValue`), the declarations at PyRxCore/PyBrxIFC.h:195-205, and the wrapper bodies at PyRxCore/PyBrxIFC.cpp:508-521 forwarding with correct receiver, argument, and return to the SDK `Ice::IfcApi::EnumValue` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:359-377 (`const char* getValue() const` / `void setValue(const char*)`); `className` returns `"IfcEnumValue"` at PyRxCore/PyBrxIFC.cpp:518-521. The `DS.ARGS({ "val: str" })` argument name at PyRxCore/PyBrxIFC.cpp:493 matches pyrx/PyBrxBim.pyi:2810.
  Proposed fix: Add a CAD test exercising `getValue`/`setValue` and static `className` at PyRxCore/PyBrxIFC.cpp:491-495.

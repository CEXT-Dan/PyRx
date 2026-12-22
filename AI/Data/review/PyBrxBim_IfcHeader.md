---
module: PyBrxBim
class: IfcHeader
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:2959
binding: PyRxCore/PyBrxIFC.cpp:6184
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:6184 (binding side) vs AI/Data/classes_without_tests.json:694-697 (C++/SDK side)
  Evidence: `IfcHeader` is listed in `AI/Data/classes_without_tests.json:694-697` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding otherwise matches across layers: the `class_<PyIfcHeader>` chain at PyRxCore/PyBrxIFC.cpp:6184-6207 (no explicit `init<>`/`no_init`, so the default constructor applies) binds the 10 getters, 9 setters, and static `className` in pyrx/PyBrxBim.pyi:2962-2982, matching the declarations at PyRxCore/PyBrxIFC.h:1188-1209 and the wrapper bodies at PyRxCore/PyBrxIFC.cpp:6220-6318, each forwarding with the correct receiver, argument, and return to the SDK `Ice::IfcApi::Header` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:661-682. The `DS.ARGS({"val: PyBrxBim.IfcString"})` setter doc strings at PyRxCore/PyBrxIFC.cpp:6196-6204 match `val: PyBrxBim.IfcString` at pyrx/PyBrxBim.pyi:2973-2981; the C++ internal parameter name `str` (PyRxCore/PyBrxIFC.h:1199-1207) is not user-visible.
  Proposed fix: add a CAD test exercising `IfcHeader()` construction, all 10 getters, all 9 setters, and static `className` at PyRxCore/PyBrxIFC.cpp:6184-6207.

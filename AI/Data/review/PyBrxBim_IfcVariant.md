---
module: PyBrxBim
class: IfcVariant
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:3238
binding: PyRxCore/PyBrxIFC.cpp:6421
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxIFC.cpp:6444 (binding side) vs PyRxCore/PyBrxIFC.h:1275 (C++/SDK side)
  Evidence: pyi says `setSelect(self, val: PyBrxBim.IfcVectorValue, /) -> None` at pyrx/PyBrxBim.pyi:3263 and `.def` repeats `DS.ARGS({ "val: PyBrxBim.IfcVectorValue" })` at PyRxCore/PyBrxIFC.cpp:6444, but the wrapper takes `const PyIfcSelectValue& val` at PyRxCore/PyBrxIFC.h:1275 and assigns `*impObj() = *val.impObj();` at PyRxCore/PyBrxIFC.cpp:6572-6575, matching the SDK `Variant& operator=(const SelectValue&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:445. The doc string is a copy of the `setVector` line at PyRxCore/PyBrxIFC.cpp:6442; `getSelect` correctly returns `IfcSelectValue` at pyrx/PyBrxBim.pyi:3251 and PyRxCore/PyBrxIFC.cpp:6567-6570. At runtime an `IfcVectorValue` argument (as documented) does not convert to `PyIfcSelectValue`.
  Proposed fix: Change the `DS.ARGS` at PyRxCore/PyBrxIFC.cpp:6444 to `{ "val: PyBrxBim.IfcSelectValue" }` and regenerate the `.pyi`; no wrapper-body change is needed.
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:6421 (binding side) vs AI/Data/classes_without_tests.json:738-741 (C++/SDK side)
  Evidence: `IfcVariant` is listed in `AI/Data/classes_without_tests.json:738-741` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the `setSelect` finding above, the `class_<PyIfcVariant>` chain at PyRxCore/PyBrxIFC.cpp:6421-6448 matches the `.pyi` slice at pyrx/PyBrxBim.pyi:3238-3267 and the declarations at PyRxCore/PyBrxIFC.h:1247-1285, and the wrapper bodies at PyRxCore/PyBrxIFC.cpp:6452-6603 forward each getter to the corresponding SDK `Variant` getter at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:453-501 and each setter via the matching `operator=` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:434-449; `className` returns `"IfcVariant"` at PyRxCore/PyBrxIFC.cpp:6592-6595.
  Proposed fix: Add a CAD test exercising `IfcVariant` construction, the get/set round-trips (including `setSelect` with an `IfcSelectValue`), `type()`, and static `className()`.

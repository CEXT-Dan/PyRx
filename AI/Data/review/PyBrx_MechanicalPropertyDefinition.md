---
module: PyBrx
class: MechanicalPropertyDefinition
verdict: FINDINGS
pyi: pyrx/PyBrx.pyi:310
binding: PyRxCore/PyBrxComponentCustomProperties.cpp:124
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxComponentCustomProperties.cpp:196 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\AcComponentCustomProperties.h:89 (C++/SDK side)
  Evidence: pyi says `setEnumValues(aNewEnumValues: list[tuple[str, str]])` at pyrx/PyBrx.pyi:320 and `.def("setEnumValues", ... DS.ARGS({ "aNewEnumValues:list[tuple[str,str]]" }))` at PyRxCore/PyBrxComponentCustomProperties.cpp:134, with the second tuple element being the description (cf. `enumValues()` returning `(item.value, item.description)` at PyRxCore/PyBrxComponentCustomProperties.cpp:174). The SDK struct is `BrxMechanicalPropertyEnum { AcValue value; AcString description; }` (AcComponentCustomProperties.h:89-93) and `setEnumValues(const BrxMechanicalPropertyEnums&)` at AcComponentCustomProperties.h:133. C++ does `BrxMechanicalPropertyEnum{ utf8_to_wstr(vitems.at(0)).c_str(), utf8_to_wstr(vitems.at(0)).c_str() }` at PyRxCore/PyBrxComponentCustomProperties.cpp:196 — index `0` is used for both fields, so every stored `description` duplicates the `value` and the input's second element is discarded.
  Proposed fix: Use `vitems.at(1)` for the second (description) argument at PyRxCore/PyBrxComponentCustomProperties.cpp:196, i.e. `BrxMechanicalPropertyEnum{ utf8_to_wstr(vitems.at(0)).c_str(), utf8_to_wstr(vitems.at(1)).c_str() }`.
- [INFO] TEST_GAP — pyrx/PyBrx.pyi:310 (binding side) vs AI/Data/classes_without_tests.json:568 (C++/SDK side)
  Evidence: The class is listed in `AI/Data/classes_without_tests.json` at line 568 and no entry for `MechanicalPropertyDefinition` was found in `AI/Data/tested_classes.json`. Context only — not a defect by itself; the `setEnumValues` BLOCKER above is unguarded by tests.
  Proposed fix: Add scoped CAD tests for `setEnumValues`/`enumValues` round-tripping (distinct value and description) and the other bound methods; no binding change is implied by this finding alone.

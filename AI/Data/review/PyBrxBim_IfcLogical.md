---
module: PyBrxBim
class: IfcLogical
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:3082
binding: PyRxCore/PyBrxIFC.cpp:243
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxIFC.cpp:260 vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:150
  Evidence: `PyIfcLogical(const Ice::IfcApi::Logical& other)` delegates to `PyIfcLogical(new Ice::IfcApi::Logical(), true)` and ignores `other`, unlike sibling copy constructors e.g. `PyIfcBinary` at PyRxCore/PyBrxIFC.cpp:185-188 (`new Ice::IfcApi::Binary(other)`). SDK `Logical` has a copy constructor (`IfcApi.h:150`). Reachable via `PyIfcVariant::getLogical()` at PyRxCore/PyBrxIFC.cpp:6527-6529, which returns `PyIfcLogical{ impObj()->getLogical() }`, so the returned value is always a default-constructed `Logical` and `isKnown()`/`isUnknown()` report the default state instead of the source value.
  Proposed fix: Change line 261 to `: PyIfcLogical(new Ice::IfcApi::Logical(other), true)`.
- [INFO] TEST_GAP — pyrx/PyBrxBim.pyi:3082 vs AI/Data/classes_without_tests.json:716
  Evidence: `IfcLogical` is listed in `classes_without_tests.json`; no CAD test covers `isKnown()`/`isUnknown()`/`className()` or the copy-constructor path above.
  Proposed fix: Add a CAD test exercising `IfcLogical` construction and `IfcVariant.getLogical()` round-trip.

---
module: PyBrxBim
class: IfcSelectValue
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:3186
binding: PyRxCore/PyBrxIFC.cpp:433
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxIFC.cpp:436 (binding side) vs PyRxCore/PyBrxIFC.cpp:462-465 (C++/SDK side)
  Evidence: `.def("setValue", &PyIfcSelectValue::tag, DS.ARGS({ "tag: str","val: PyBrxBim.IfcVariant" }))` at PyRxCore/PyBrxIFC.cpp:436 binds the zero-argument `std::string tag() const` at PyRxCore/PyBrxIFC.cpp:457-460 instead of the two-argument `Ice::IfcApi::Result setValue(const std::string& tag, const PyIfcVariant& val) const` declared at PyRxCore/PyBrxIFC.h:182 and implemented at PyRxCore/PyBrxIFC.cpp:462-465, which forwards to `Ice::IfcApi::SelectValue::setValue(const char* tag, const Variant&)` returning `Result` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:340. The `DS.ARGS` names at PyRxCore/PyBrxIFC.cpp:436 and the `.pyi` signature at pyrx/PyBrxBim.pyi:3197 match the intended `setValue`, but a Python call with `(tag, val)` cannot invoke the bound zero-argument `tag()` and no value is ever set. The remaining bindings match: `getValue` (PyRxCore/PyBrxIFC.cpp:434, 452-455 vs SDK IfcApi.h:319), `tag` (PyRxCore/PyBrxIFC.cpp:435, 457-460 vs SDK IfcApi.h:329), `isNull` (PyRxCore/PyBrxIFC.cpp:437, 467-470 vs SDK IfcApi.h:350), static `className` (PyRxCore/PyBrxIFC.cpp:438, 472-475), and `no_init` (PyRxCore/PyBrxIFC.cpp:433 vs pyrx/PyBrxBim.pyi:3187-3191).
  Proposed fix: Change PyRxCore/PyBrxIFC.cpp:436 to bind `&PyIfcSelectValue::setValue`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxBim.pyi:3197 (binding side) vs PyRxCore/PyBrxIFC.h:182 (C++/SDK side)
  Evidence: `.pyi` says `def setValue(self, tag: str, val: PyBrxBim.IfcVariant, /) -> str:` at pyrx/PyBrxBim.pyi:3197, reflecting the misbound zero-argument `std::string tag()` at PyRxCore/PyBrxIFC.cpp:436, 457-460. The wrapper declaration at PyRxCore/PyBrxIFC.h:182 and implementation at PyRxCore/PyBrxIFC.cpp:462-465 return `Ice::IfcApi::Result`, matching the SDK `Result setValue(const char* tag, const Variant&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:340; that enum is exported to Python as `IfcResult` at PyRxCore/PyBrxBim.cpp:213.
  Proposed fix: After fixing the binding at PyRxCore/PyBrxIFC.cpp:436, regenerate the `.pyi` so `setValue` returns `IfcResult` instead of `str`.
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:433 (binding side) vs AI/Data/classes_without_tests.json:726-729 (C++/SDK side)
  Evidence: `IfcSelectValue` is listed in AI/Data/classes_without_tests.json:726-729 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. No CAD test covers this class, including the defective `setValue` binding above.
  Proposed fix: Add a CAD test exercising `setValue`/`getValue`/`tag`, `isNull`, and static `className` at PyRxCore/PyBrxIFC.cpp:433-438.

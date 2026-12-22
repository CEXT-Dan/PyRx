---
module: PyBrxBim
class: IfcSelectorDesc
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:3200
binding: PyRxCore/PyBrxIFC.cpp:400
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxIFC.cpp:400-402 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:291-293 (C++/SDK side)
  Evidence: The `class_<PyIfcSelectorDesc>("IfcSelectorDesc")` chain at PyRxCore/PyBrxIFC.cpp:400-402 binds only static `className`, matching pyrx/PyBrxBim.pyi:3200-3204 (`__init__`, generated `__reduce__`, static `className`) and the declarations at PyRxCore/PyBrxIFC.h:156-163, but the SDK `Ice::IfcApi::SelectorDesc` also declares `operator const char* () const` (IfcApi.h:291) and `static const SelectorDesc* find(const char* Name)` (IfcApi.h:293); neither has a wrapper, `.def`, or `.pyi` entry. The bound surface is otherwise correct: the implicit `init<>` (no `init<>`/`no_init` at PyRxCore/PyBrxIFC.cpp:400) matches `__init__(self, /)` at pyrx/PyBrxBim.pyi:3201 via the default constructor at PyRxCore/PyBrxIFC.cpp:405-408 forwarding to `new Ice::IfcApi::SelectorDesc()` (SDK default constructor at IfcApi.h:286), and static `className` at PyRxCore/PyBrxIFC.cpp:401, 415-418 returns `"IfcSelectorDesc"`.
  Proposed fix: Add a `name()` wrapper following the `PyIfcEntityDesc::name()` pattern at PyRxCore/PyBrxIFC.cpp:1481-1484 for the `operator const char*` conversion, and a static `find(const std::string&)` wrapper for `IfcApi.h:293` (adding a `const Ice::IfcApi::SelectorDesc*` constructor analogous to `PyIfcEntityDesc(const EntityDesc*)` at PyRxCore/PyBrxIFC.h:219); bind both in the chain at PyRxCore/PyBrxIFC.cpp:400-402 so the `.pyi` regenerates.
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:400 (binding side) vs AI/Data/classes_without_tests.json:730-733 (C++/SDK side)
  Evidence: `IfcSelectorDesc` is listed in AI/Data/classes_without_tests.json:730-733 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the MISSING_BINDING finding above, the reviewed layers agree: `.pyi` pyrx/PyBrxBim.pyi:3200-3204, binding PyRxCore/PyBrxIFC.cpp:400-402, header PyRxCore/PyBrxIFC.h:156-168, and wrapper bodies PyRxCore/PyBrxIFC.cpp:405-426 (default/pointer constructors, `className`, and `impObj` with null check and correct `SelectorDesc*` cast).
  Proposed fix: Add a CAD test exercising `IfcSelectorDesc()` construction and static `className`, plus the newly bound `name`/`find` once added.

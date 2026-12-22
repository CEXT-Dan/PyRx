---
module: PyBrxBim
class: BimPly
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:572
binding: PyRxCore/PyBrxBimObject.cpp:1795
---
## Findings
- [BLOCKER] DEFAULT — PyRxCore/PyBrxBimObject.cpp:1797 (binding side) vs PyRxCore/PyBrxBimObject.h:437 and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1088 (C++/SDK side)
  Evidence: pyi says `__init__(material: PyBrxBim.BimMaterial, function: PyBrxBim.MaterialFunction = PyBrxBim.MaterialFunction.eNone, thickness: float = 1.0)` at pyrx/PyBrxBim.pyi:576-582 and the `DS.CTOR` text at PyRxCore/PyBrxBimObject.cpp:1792 repeats those defaults, and the C++ defaults exist in the wrapper declaration at PyRxCore/PyBrxBimObject.h:437 and definition at PyRxCore/PyBrxBimObject.cpp:1808, matching the SDK `BrxBimPly(const BrxBimMaterial& material, EMaterialFunction function = eNone, double thickness = 1.0)` at BuildingElements.h:1088. But the binding `init<const PyBrxBimMaterial&, EMaterialFunction, double>(DS.CTOR(ctor))` at PyRxCore/PyBrxBimObject.cpp:1797 supplies no `arg()` defaults and no shorter `init<>` overloads, so 1- and 2-argument calls fail at runtime despite the stub. The body at PyRxCore/PyBrxBimObject.cpp:1808-1809 otherwise forwards `*material.impObj(), function, thickness` in the correct order and types. The `init<>()` at PyRxCore/PyBrxBimObject.cpp:1796, `cast` at PyRxCore/PyBrxBimObject.cpp:1798 / PyRxCore/PyBrxBimObject.h:442 / PyRxCore/PyBrxBimObject.cpp:1828-1831, and `className` at PyRxCore/PyBrxBimObject.cpp:1799 / PyRxCore/PyBrxBimObject.h:443 / PyRxCore/PyBrxBimObject.cpp:1833-1836 all match the `.pyi` (the `*args` fallback at pyrx/PyBrxBim.pyi:584 and `__reduce__` at pyrx/PyBrxBim.pyi:585 are generated stubs, not separate `.def`s); no other mismatch was found.
  Proposed fix: add `arg("function") = eNone` and `arg("thickness") = 1.0` to the `init<...>` at PyRxCore/PyBrxBimObject.cpp:1797, or bind shorter `init<>` overloads forwarding the C++ defaults.
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:1795 (binding side) vs AI/Data/classes_without_tests.json:624 (C++/SDK side)
  Evidence: `BimPly` is listed in `AI/Data/classes_without_tests.json:624` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: add a CAD test exercising `BimPly()`, `BimPly(material)`, `BimPly(material, function)` and `BimPly(material, function, thickness)`, plus `cast()` and `className()`.

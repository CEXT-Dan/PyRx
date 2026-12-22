---
module: PyBrxBim
class: BimAssets
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:175
binding: PyRxCore/PyBrxBimObject.cpp:1753
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:1753 (binding side) vs AI/Data/classes_without_tests.json:582-585 (C++/SDK side)
  Evidence: `BimAssets` is listed in `AI/Data/classes_without_tests.json:582-585` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyBrxBimObject.cpp:1753 matches the non-instantiable `__init__` at pyrx/PyBrxBim.pyi:176-180, and `__reduce__` at pyrx/PyBrxBim.pyi:181 is the generated stub entry, not a separate `.def`. The sole `.def("className", &PyBrxBimAssets::className, DS.SARGS()).staticmethod("className")` at PyRxCore/PyBrxBimObject.cpp:1754 matches `@staticmethod def className() -> str` at pyrx/PyBrxBim.pyi:182-183, the declaration `static std::string className()` at PyRxCore/PyBrxBimObject.h:423, and the body returning `"BimAssets"` at PyRxCore/PyBrxBimObject.cpp:1773-1776. The internal-only constructors at PyRxCore/PyBrxBimObject.cpp:1758-1771 use the correct SDK type `BrxBimMaterial::BimAssets`, including its copy constructor at M:\Dev\ArxSdk\BRXSDKV25_1_05\inc\BrxSpecific\bim\BuildingElements.h:1042, and `impObj` casts to the same type at PyRxCore/PyBrxBimObject.cpp:1778-1784.
  Proposed fix: Add a CAD test asserting `PyBrxBim.BimAssets.className() == "BimAssets"` and that direct instantiation raises.

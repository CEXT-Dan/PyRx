---
module: PyBrxBim
class: BimProfile
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:609
binding: PyRxCore/PyBrxBimObject.cpp:1916
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:1916 (binding side) vs AI/Data/classes_without_tests.json:630-633 (C++/SDK side)
  Evidence: `BimProfile` is listed in `AI/Data/classes_without_tests.json:630-633` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `init<>()` and `init<const PyDbObjectId&>` at PyRxCore/PyBrxBimObject.cpp:1917-1918 match the two `@overload` `__init__` entries at pyrx/PyBrxBim.pyi:610-613 (the `*args` entry at pyrx/PyBrxBim.pyi:614-615 and `__reduce__` at pyrx/PyBrxBim.pyi:616 are generated stubs, not separate `.def`s), the declarations at PyRxCore/PyBrxBimObject.h:474-475, and the bodies at PyRxCore/PyBrxBimObject.cpp:1923-1931, which forward to the SDK constructors at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1335-1336 via `id.m_id` (`AcDbObjectId`, PyRxCore/PyDbObjectId.h:46). The `DS.CTOR` overload text at PyRxCore/PyBrxBimObject.cpp:1911-1913 uses the same parameter names as the `.pyi`. The copy/pointer/`pObject`+`autoDelete` constructors at PyRxCore/PyBrxBimObject.h:476-478 / PyRxCore/PyBrxBimObject.cpp:1933-1946 are internal only (the copy constructor forwards to the SDK copy constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1339); static `className` at PyRxCore/PyBrxBimObject.cpp:1919 matches pyrx/PyBrxBim.pyi:617-618 and returns `"BimProfile"` at PyRxCore/PyBrxBimObject.cpp:1948-1951. There are no properties, defaults, or `DS.ARGS`/`arg()` mismatches in this class's own chain, and no wrapper-declared method is left unbound.
  Proposed fix: Add a CAD test exercising `BimProfile()` and `BimProfile(id)` plus `className()`.

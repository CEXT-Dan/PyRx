---
module: PyBrxBim
class: BimLinearGeometry
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:485
binding: PyRxCore/PyBrxBimObject.cpp:1970
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:1970 (binding side) vs AI/Data/classes_without_tests.json:606-609 (C++/SDK side)
  Evidence: `BimLinearGeometry` is listed in `AI/Data/classes_without_tests.json:606-609` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `init<>()` and `init<const PyDbObjectId&>` at PyRxCore/PyBrxBimObject.cpp:1971-1972 match the two `@overload` `__init__` entries at pyrx/PyBrxBim.pyi:486-489 (the `*args` entry at pyrx/PyBrxBim.pyi:491 and `__reduce__` at pyrx/PyBrxBim.pyi:492 are generated stubs, not separate `.def`s), the declarations at PyRxCore/PyBrxBimObject.h:493-494, and the bodies at PyRxCore/PyBrxBimObject.cpp:1977-1985, which forward to the SDK constructors at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1482-1483 via `id.m_id` (`AcDbObjectId`, PyRxCore/PyDbObjectId.h:46). The `DS.CTOR` overload text at PyRxCore/PyBrxBimObject.cpp:1965-1967 uses the same parameter names as the `.pyi`. The copy/pointer/`pObject`+`autoDelete` constructors at PyRxCore/PyBrxBimObject.h:495-497 / PyRxCore/PyBrxBimObject.cpp:1987-2000 are internal only (the copy constructor forwards to the SDK copy constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1486); static `className` at PyRxCore/PyBrxBimObject.cpp:1973 matches pyrx/PyBrxBim.pyi:493-494 and returns `"BimLinearGeometry"` at PyRxCore/PyBrxBimObject.cpp:2002-2005. There are no properties, defaults, or `DS.ARGS`/`arg()` mismatches in this class's own chain.
  Proposed fix: Add a CAD test exercising `BimLinearGeometry()` and `BimLinearGeometry(id)` plus `className()`.

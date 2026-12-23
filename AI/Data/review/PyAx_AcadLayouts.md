---
module: PyAx
class: AcadLayouts
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4035
binding: PyRxCore/PyAcadDbObject.cpp:3922
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:3922 (binding side) vs AI/Data/classes_without_tests.json:166-169 (C++/SDK side)
  Evidence: `PyAx.AcadLayouts` is listed in `AI/Data/classes_without_tests.json:166-169` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:3922 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:4037-4041, and `__reduce__` at pyrx/PyAx.pyi:4043 is generated stub boilerplate also present on the base `AcadObject` at pyrx/PyAx.pyi:4515, not shadowed by this class's own chain. All bound methods match: `count`/`add`/`item`/`items` at PyRxCore/PyAcadDbObject.cpp:3923-3926 vs pyrx/PyAx.pyi:4049,4044,4050,4051 and wrappers at PyRxCore/PyAcadDbObject.cpp:3939-3963 forwarding to `GetCount`/`Add`/`GetItem`/`GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:3715-3755; `cast`/`className` at PyRxCore/PyAcadDbObject.cpp:3927-3928 vs pyrx/PyAx.pyi:4046,4048 and wrappers at PyRxCore/PyAcadDbObject.cpp:3965-3973; `__getitem__` at PyRxCore/PyAcadDbObject.cpp:3929 reuses `item` vs pyrx/PyAx.pyi:4036; `__iter__` at PyRxCore/PyAcadDbObject.cpp:3930 uses `range(begin, end)` with `begin`/`end`/`filliterator` at PyRxCore/PyAcadDbObject.cpp:3983-4001 vs pyrx/PyAx.pyi:4042. Declarations in PyRxCore/PyAcadDbObject.h:1014-1031 and PyRxCore/PyAcadDbObjectImpl.h:839-851 match, and the SDK declares the corresponding methods `Item`/`get_Count`/`get__NewEnum`/`Add` at M:\Dev\ArxSdk\ARX2005\inc\axdb.h:22025-22065, with `DS.ARGS`/`DS.SARGS` usage consistent with instance/static methods.
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`/`__getitem__`, `items`, `__iter__`, `cast`, and `className` for `AcadLayouts` via a database/document.

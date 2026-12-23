---
module: PyAx
class: AcadRegisteredApplications
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5363
binding: PyRxCore/PyAcadDbObject.cpp:1908
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:1908 (binding side) vs AI/Data/classes_without_tests.json:294-297 (test inventory side)
  Evidence: `PyAx.AcadRegisteredApplications` is listed in `AI/Data/classes_without_tests.json:294-297` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:1908 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:5365-5369, and `__reduce__` at pyrx/PyAx.pyi:5371 is generated stub boilerplate, not shadowed by this class's own chain. All bound methods match: `count`/`add`/`item`/`items` at PyRxCore/PyAcadDbObject.cpp:1909-1912 vs pyrx/PyAx.pyi:5372,5377-5379 and declarations at PyRxCore/PyAcadDbObject.h:542-545, with wrapper bodies at PyRxCore/PyAcadDbObject.cpp:1925-1949 forwarding in order to `GetCount`/`Add`/`GetItem`/`GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:1660-1700 for the SDK `get_Count`/`Add`/`Item`/`get__NewEnum` members of `IAcadRegisteredApplications` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:22156-22168; `item`/`add`/`items`/`filliterator` wrap results as `PyAcadRegisteredApplication` (PyRxCore/PyAcadDbObject.cpp:1934,1939,1947,1975). Static `cast`/`className` at PyRxCore/PyAcadDbObject.cpp:1913-1914 vs pyrx/PyAx.pyi:5373-5376 use `DS.SARGS` + `.staticmethod(...)` and return `PyAcadObjectCast<PyAcadRegisteredApplications>` / `"AcadRegisteredApplications"` at PyRxCore/PyAcadDbObject.cpp:1951-1959; `__getitem__` rebinds `item` and `__iter__` binds `range(&PyAcadRegisteredApplications::begin, &PyAcadRegisteredApplications::end)` at PyRxCore/PyAcadDbObject.cpp:1915-1916 vs pyrx/PyAx.pyi:5364,5370. `DS.ARGS` parameter names match the pyi (`name: str`, `index: int`, `otherObject: PyAx.AcadObject`).
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`/`__getitem__`, `items`, `__iter__`, and static `cast`/`className` for `AcadRegisteredApplications`.

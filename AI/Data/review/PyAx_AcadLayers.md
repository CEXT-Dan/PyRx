---
module: PyAx
class: AcadLayers
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4002
binding: PyRxCore/PyAcadDbObject.cpp:1284
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:1284 (binding side) vs AI/Data/classes_without_tests.json:162-165 (test inventory side)
  Evidence: `PyAx.AcadLayers` is listed in `AI/Data/classes_without_tests.json:162-165` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:1284 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:4004-4008, and `__reduce__` at pyrx/PyAx.pyi:4010 is generated stub boilerplate, not shadowed by this class's own chain. All bound methods match: `count`/`add`/`item`/`items` at PyRxCore/PyAcadDbObject.cpp:1285-1288 vs pyrx/PyAx.pyi:4011,4016-4018 and declarations at PyRxCore/PyAcadDbObject.h:378-381, with wrapper bodies at PyRxCore/PyAcadDbObject.cpp:1301-1325 forwarding in order to `GetCount`/`Add`/`GetItem`/`GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:1234-1274 for the SDK `get_Count`/`Add`/`Item`/`get__NewEnum` members of `IAcadLayers` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:20105-20117; `item` and `items`/`filliterator` wrap results as `PyAcadLayer` (PyRxCore/PyAcadDbObject.cpp:1310,1323,1351). Static `cast`/`className` at PyRxCore/PyAcadDbObject.cpp:1289-1290 vs pyrx/PyAx.pyi:4012-4015 use `DS.SARGS` + `.staticmethod(...)` and return `PyAcadObjectCast<PyAcadLayers>` / `"AcadLayers"` at PyRxCore/PyAcadDbObject.cpp:1327-1335; `__getitem__` rebinds `item` and `__iter__` binds `range(&PyAcadLayers::begin, &PyAcadLayers::end)` at PyRxCore/PyAcadDbObject.cpp:1291-1292 vs pyrx/PyAx.pyi:4003,4009. `DS.ARGS` parameter names match the pyi (`name: str`, `index: int`, `otherObject: PyAx.AcadObject`).
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`/`__getitem__`, `items`, `__iter__`, and static `cast`/`className` for `AcadLayers`.

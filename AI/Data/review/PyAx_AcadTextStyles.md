---
module: PyAx
class: AcadTextStyles
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:6282
binding: PyRxCore/PyAcadDbObject.cpp:2130
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:2130 (binding side) vs AI/Data/classes_without_tests.json:346-349 (test inventory side)
  Evidence: `PyAx.AcadTextStyles` is listed in `AI/Data/classes_without_tests.json:346-349` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:2130 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:6284-6288, and `__reduce__` at pyrx/PyAx.pyi:6290 is generated stub boilerplate, not shadowed by this class's own chain. All bound methods match: `count`/`add`/`item`/`items` at PyRxCore/PyAcadDbObject.cpp:2131-2134 vs pyrx/PyAx.pyi:6291,6296-6298 and declarations at PyRxCore/PyAcadDbObject.h:601-604, with wrapper bodies at PyRxCore/PyAcadDbObject.cpp:2147-2171 forwarding in order to `GetCount`/`Add`/`GetItem`/`GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:1851-1892 for the SDK `Item`/`get_Count`/`Add`/`get__NewEnum` members of `IAcadTextStyles` at M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:21202-21221; `item`, `items`, and `filliterator` wrap results as `PyAcadTextStyle` (PyRxCore/PyAcadDbObject.cpp:2156,2169,2197). Static `cast`/`className` at PyRxCore/PyAcadDbObject.cpp:2135-2136 vs pyrx/PyAx.pyi:6292-6295 use `DS.SARGS` + `.staticmethod(...)` and return `PyAcadObjectCast<PyAcadTextStyles>` / `"AcadTextStyles"` at PyRxCore/PyAcadDbObject.cpp:2173-2181; `__getitem__` rebinds `item` and `__iter__` binds `range(&PyAcadTextStyles::begin, &PyAcadTextStyles::end)` at PyRxCore/PyAcadDbObject.cpp:2137-2138 vs pyrx/PyAx.pyi:6283,6289. `DS.ARGS` parameter names match the pyi (`name: str`, `index: int`, `otherObject: PyAx.AcadObject`).
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`/`__getitem__`, `items`, `__iter__`, and static `cast`/`className` for `AcadTextStyles`.

---
module: PyAx
class: AcadMaterials
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4444
binding: PyRxCore/PyAcadDbObject.cpp:2938
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:2938 (binding side) vs AI/Data/classes_without_tests.json:198-201 (test inventory side)
  Evidence: `PyAx.AcadMaterials` is listed in `AI/Data/classes_without_tests.json:198-201` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:2938 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:4446-4450, and `__reduce__` at pyrx/PyAx.pyi:4452 is generated stub boilerplate, not shadowed by this class's own chain. All bound methods match: `count`/`add`/`item`/`items` at PyRxCore/PyAcadDbObject.cpp:2939-2942 vs pyrx/PyAx.pyi:4453,4458-4460 and declarations at PyRxCore/PyAcadDbObject.h:822-825, with wrapper bodies at PyRxCore/PyAcadDbObject.cpp:2955-2979 forwarding in order to `GetCount`/`Add`/`GetItem`/`GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:2570-2610 for the SDK `get_Count`/`Add`/`Item`/`get__NewEnum` members of `IAcadMaterials` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:21283-21295; `item`, `items`, and `filliterator` wrap results as `PyAcadMaterial` (PyRxCore/PyAcadDbObject.cpp:2964,2977,3005). Static `cast`/`className` at PyRxCore/PyAcadDbObject.cpp:2943-2944 vs pyrx/PyAx.pyi:4454-4457 use `DS.SARGS` + `.staticmethod(...)` and return `PyAcadObjectCast<PyAcadMaterials>` / `"AcadMaterials"` at PyRxCore/PyAcadDbObject.cpp:2981-2989; `__getitem__` rebinds `item` and `__iter__` binds `range(&PyAcadMaterials::begin, &PyAcadMaterials::end)` at PyRxCore/PyAcadDbObject.cpp:2945-2946 vs pyrx/PyAx.pyi:4445,4451. `DS.ARGS` parameter names match the pyi (`name: str`, `index: int`, `otherObject: PyAx.AcadObject`).
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`/`__getitem__`, `items`, `__iter__`, and static `cast`/`className` for `AcadMaterials`.

---
module: PyAx
class: AcadPlotConfigurations
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4696
binding: PyRxCore/PyAcadDbObject.cpp:2734
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:2734 (binding side) vs AI/Data/classes_without_tests.json:226-229 (test inventory side)
  Evidence: `PyAx.AcadPlotConfigurations` is listed in `AI/Data/classes_without_tests.json:226-229` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:2734 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:4698-4702, and `__reduce__` at pyrx/PyAx.pyi:4704 is generated stub boilerplate, not shadowed by this class's own chain. All bound methods match: `count`/`add`/`item`/`items` at PyRxCore/PyAcadDbObject.cpp:2735-2738 vs pyrx/PyAx.pyi:4705,4710-4712 and declarations at PyRxCore/PyAcadDbObject.h:754-757, with wrapper bodies at PyRxCore/PyAcadDbObject.cpp:2751-2775 forwarding in order to `GetCount`/`Add`/`GetItem`/`GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:2435-2467 (declared at PyRxCore/PyAcadDbObjectImpl.h:613-616) for the SDK `get_Count`/`Add`/`Item`/`get__NewEnum` members of `IAcadPlotConfigurations` at M:\Dev\ArxSdk\ARX2016\inc-x64\axdb.h:21912-21929; `item`/`__getitem__` and `items`/`filliterator` wrap results as `PyAcadPlotConfiguration` (PyRxCore/PyAcadDbObject.cpp:2756-2761,2768-2775,2795-2802). Static `cast`/`className` at PyRxCore/PyAcadDbObject.cpp:2739-2740 vs pyrx/PyAx.pyi:4706-4709 use `DS.SARGS` + `.staticmethod(...)` and return `PyAcadObjectCast<PyAcadPlotConfigurations>` / `"AcadPlotConfigurations"` at PyRxCore/PyAcadDbObject.cpp:2777-2785; `__getitem__` rebinds `item` and `__iter__` binds `range(&PyAcadPlotConfigurations::begin, &PyAcadPlotConfigurations::end)` at PyRxCore/PyAcadDbObject.cpp:2741-2742 vs pyrx/PyAx.pyi:4697,4703. `DS.ARGS` parameter names match the pyi (`name: str`, `index: int`, `otherObject: PyAx.AcadObject`).
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`/`__getitem__`, `items`, `__iter__`, and static `cast`/`className` for `AcadPlotConfigurations`.

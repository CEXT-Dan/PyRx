---
module: PyAx
class: AcadMenuGroups
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4494
binding: PyRxCore/PyAcadObject.cpp:3715
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:3715 (binding side) vs AI/Data/classes_without_tests.json:210-213 (test inventory side)
  Evidence: `PyAx.AcadMenuGroups` is listed in `AI/Data/classes_without_tests.json:210-213` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadObject.cpp:3715 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:4496-4500, and `__reduce__` at pyrx/PyAx.pyi:4501 is generated stub boilerplate, not shadowed by this class's own chain. `count`, `item`/`__getitem__`, and static `className` at PyRxCore/PyAcadObject.cpp:3716-3717,3720-3721 match pyrx/PyAx.pyi:4504-4505,4495,4502-4503 and the declarations at PyRxCore/PyAcadObject.h:927-928,931, with wrapper bodies at PyRxCore/PyAcadObject.cpp:3730-3740,3752-3755 forwarding to `GetCount`/`GetItem` at PyRxCore/PyAcadObjectImpl.cpp:4280-4293 for SDK `get_Count`/`Item` at M:\Dev\ArxSdk\ARX2024\inc-x64\acadi.h:103519-103520,103512-103514. `load` is bound as two overloads, `load1` (one argument, bare) and `load2` (two arguments, `DS.ARGS` at PyRxCore/PyAcadObject.cpp:3718-3719), whose arity set {1, 2} matches the single pyi signature with optional `baseMenu` at pyrx/PyAx.pyi:4506; the bodies at PyRxCore/PyAcadObject.cpp:3742-3750 forward in order to `Load` at PyRxCore/PyAcadObjectImpl.cpp:4295-4310 for SDK `Load(BSTR, [optional] VARIANT BaseMenu, ...)` at M:\Dev\ArxSdk\ARX2024\inc-x64\acadi.h:103528-103531. No signature, default, overload, property, or copy-paste mismatch was found in this class's own chain.
  Proposed fix: Add a CAD test exercising `count`, `item`/`__getitem__`, `load` with and without `baseMenu`, and static `className` for `PyAx.AcadMenuGroups` via `AcadApplication.menuGroups()`.

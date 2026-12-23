---
module: PyAx
class: AcadPopupMenus
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4872
binding: PyRxCore/PyAcadObject.cpp:4033
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:4033 (binding side) vs AI/Data/classes_without_tests.json:242-245 (test inventory side)
  Evidence: `PyAx.AcadPopupMenus` is listed in `AI/Data/classes_without_tests.json:242-245` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadObject.cpp:4033 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:4874-4878, and `__reduce__` at pyrx/PyAx.pyi:4879 is generated stub boilerplate, not shadowed by this class's own chain. `count`, `item`/`__getitem__`, `parent`, `add`, `insertMenuInMenuBar`, `removeMenuFromMenuBar`, and static `className` at PyRxCore/PyAcadObject.cpp:4034-4041 match pyrx/PyAx.pyi:4880-4887 and the declarations at PyRxCore/PyAcadObject.h:1014-1020, with wrapper bodies at PyRxCore/PyAcadObject.cpp:4050-4085 forwarding in order to `GetCount`/`GetItem`/`GetParent`/`Add`/`InsertMenuInMenuBar`/`RemoveMenuFromMenuBar` at PyRxCore/PyAcadObjectImpl.cpp:4586-4627 for SDK `get_Count`/`Item`/`get_Parent`/`Add`/`InsertMenuInMenuBar`/`RemoveMenuFromMenuBar` at M:\Dev\ArxSdk\ARX2005\inc\acadi.h:98904-98906,98879-98882,98928-98930,98940-98943,98953-98956,98966-98968. `className` is static in both the binding (PyRxCore/PyAcadObject.cpp:4041) and the header (PyRxCore/PyAcadObject.h:1020) and returns `"AcadPopupMenus"` at PyRxCore/PyAcadObject.cpp:4082-4085. No signature, default, overload, property, or copy-paste mismatch was found in this class's own chain.
  Proposed fix: Add a CAD test exercising `count`, `item`/`__getitem__`, `parent`, `add`, `insertMenuInMenuBar`, `removeMenuFromMenuBar`, and static `className` for `PyAx.AcadPopupMenus` via `AcadMenuGroup.menus()`.

---
module: PyAx
class: AcadToolbars
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:6396
binding: PyRxCore/PyAcadObject.cpp:4407
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:4407 (binding side) vs AI/Data/classes_without_tests.json:362-365 (test inventory side)
  Evidence: `PyAx.AcadToolbars` is listed in `AI/Data/classes_without_tests.json:362-365` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadObject.cpp:4407 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:6398-6402, and `__reduce__` at pyrx/PyAx.pyi:6403 is generated stub boilerplate, not shadowed by this class's own chain. `count`, `item`/`__getitem__`, `parent`, `largeButtons`, `setLargeButtons`, `add`, and static `className` at PyRxCore/PyAcadObject.cpp:4408-4415 match pyrx/PyAx.pyi:6404-6411,6397 and the declarations at PyRxCore/PyAcadObject.h:1109-1115, including parameter names/types in `DS.ARGS` (`idx : int`, `index: int`, `largeButtons:bool`, `toolbarName:str`). Wrapper bodies at PyRxCore/PyAcadObject.cpp:4424-4459 forward in order to `GetCount`/`GetItem`/`GetParent`/`GetLargeButtons`/`SetLargeButtons`/`Add` at PyRxCore/PyAcadObjectImpl.cpp:4953-4993 for SDK `get_Count`/`Item`/`get_Parent`/`get_LargeButtons`/`put_LargeButtons`/`Add` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:119330-119331,119323-119325,119336-119337,119339-119340,119342-119343,119345-119347. `className` is static in both the binding (PyRxCore/PyAcadObject.cpp:4415) and the header (PyRxCore/PyAcadObject.h:1115) and returns `"AcadToolbars"` at PyRxCore/PyAcadObject.cpp:4456-4459. No signature, default, overload, property, or copy-paste mismatch was found in this class's own chain.
  Proposed fix: Add a CAD test exercising `count`, `item`/`__getitem__`, `parent`, `largeButtons`/`setLargeButtons`, `add`, and static `className` for `PyAx.AcadToolbars`.

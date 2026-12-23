---
module: PyAx
class: AcadMenuBar
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4462
binding: PyRxCore/PyAcadObject.cpp:3590
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcadObject.cpp:3592 (binding side) vs PyRxCore/PyAcadObject.h:885 (C++/SDK side)
  Evidence: The `item` binding uses `DS.ARGS({ "index" })` with a bare parameter and no `: int` type at PyRxCore/PyAcadObject.cpp:3592, so the generated stub is unannotated at pyrx/PyAx.pyi:4473 (`def item(self, index, /) -> AcadPopupMenu: ...`). The same function bound as `__getitem__` at PyRxCore/PyAcadObject.cpp:3593 correctly uses `DS.ARGS({ "index: int" })` and pyrx/PyAx.pyi:4463 is typed. C++ declares `PyAcadPopupMenu item(long index) const` at PyRxCore/PyAcadObject.h:885 (body at PyRxCore/PyAcadObject.cpp:3608-3613), forwarding via `PyIAcadMenuBarImpl::GetItem(long index)` at PyRxCore/PyAcadObjectImpl.h:793 / PyRxCore/PyAcadObjectImpl.cpp:4184-4189 to the SDK `Item(VARIANT index, IAcadPopupMenu **pItem)` at M:\Dev\ArxSdk\ARX2009\inc-x64\acadi.h:126737-126739. `DS.ARGS` is docstring-only (PyRxCore/PyDocString.cpp:18-31), so runtime dispatch is unaffected; only the documented type is missing.
  Proposed fix: Change the `item` `DS.ARGS` at PyRxCore/PyAcadObject.cpp:3592 to `{ "index: int" }` and regenerate pyrx/PyAx.pyi:4473.
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:3590 (binding side) vs AI/Data/classes_without_tests.json:202-205 (C++/SDK side)
  Evidence: `PyAx.AcadMenuBar` is listed in `AI/Data/classes_without_tests.json:202-205` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the finding above, the chain at PyRxCore/PyAcadObject.cpp:3590-3595 matches the `.pyi` slice at pyrx/PyAx.pyi:4462-4473 and the declarations at PyRxCore/PyAcadObject.h:879-891: `no_init` matches the non-instantiable `__init__` at pyrx/PyAx.pyi:4464-4468 and `__reduce__` at pyrx/PyAx.pyi:4469 is generated stub boilerplate. `count` (PyRxCore/PyAcadObject.cpp:3591, body :3603-3606) forwards to `GetCount()` at PyRxCore/PyAcadObjectImpl.cpp:4177-4182 calling the SDK `get_Count(long *count)` at M:\Dev\ArxSdk\ARX2009\inc-x64\acadi.h:126744-126745; `item`/`__getitem__` forward as cited above; `className` is static in both the binding (PyRxCore/PyAcadObject.cpp:3594) and the header (PyRxCore/PyAcadObject.h:886) and returns `"AcadMenuBar"` at PyRxCore/PyAcadObject.cpp:3615-3618. No swapped arguments, wrong receivers, or wrong constants were found.
  Proposed fix: Add a CAD test exercising `count`, `item`/`__getitem__`, and `className` for `AcadMenuBar` via `AcadApplication.menuBar()`.

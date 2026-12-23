---
module: PyAx
class: AcadBlocks
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2235
binding: PyRxCore/PyAcadApplication.cpp:900
---
## Findings
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyAcadApplication.cpp:903 (binding side) vs PyRxCore/PyAcadApplication.h:256 (C++/SDK side)
  Evidence: pyi says `def item(index: int, /) -> AcadBlock:` at pyrx/PyAx.pyi:2252 with no `self`, and the `.def` repeats that doc signature via `DS.SARGS({ "index: int" })` at PyRxCore/PyAcadApplication.cpp:903. `PyDocString::SARGS` emits no `self` (PyRxCore/PyDocString.cpp:77-88), unlike `DS.ARGS` which prepends `self` (PyRxCore/PyDocString.cpp:18-31). But C++ declares `PyAcadBlock item(long ind) const` as a non-static instance method at PyRxCore/PyAcadApplication.h:256, implemented at PyRxCore/PyAcadApplication.cpp:924, so the runtime call takes `self` implicitly. The same function bound as `__getitem__` at PyRxCore/PyAcadApplication.cpp:909 correctly uses `DS.ARGS({ "index: int" })` and pyi shows `__getitem__(self, index: int, /)` at pyrx/PyAx.pyi:2236. Runtime arity is unaffected; this is a `DS.ARGS`-doc/pyi-only drift.
  Proposed fix: Change the `item` binding at PyRxCore/PyAcadApplication.cpp:903 from `DS.SARGS` to `DS.ARGS({ "index: int" })` and regenerate the pyi as `def item(self, index: int, /) -> AcadBlock: ...`.
- [INFO] TEST_GAP — PyRxCore/PyAcadApplication.cpp:900 (binding side) vs AI/Data/classes_without_tests.json:66-69 (C++/SDK side)
  Evidence: `PyAx.AcadBlocks` is listed in AI/Data/classes_without_tests.json:66-69 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The remaining bindings at PyRxCore/PyAcadApplication.cpp:900-911 match pyrx/PyAx.pyi:2235-2253, PyRxCore/PyAcadApplication.h:249-268, and the wrapper/impl bodies at PyRxCore/PyAcadApplication.cpp:914-986 and PyRxCore/PyAcadApplicationImpl.cpp:845-894 against `IAcadBlocks` at M:\Dev\ArxSdk\ARX2002\inc\acad15.h:18298-18311.
  Proposed fix: Add a CAD test exercising `has`, `count`, `item`/`__getitem__`, `add`, `blocks`/`items`, and `__iter__` for `AcadBlocks`.

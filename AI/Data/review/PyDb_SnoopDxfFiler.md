---
module: PyDb
class: SnoopDxfFiler
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:26664
binding: PyRxCore/PyDbFiler.cpp:393
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyDbFiler.cpp:396 (binding side) vs PyRxCore/PyDbFiler.h:135 (C++/SDK side) and PyRxCore/PyDbFiler.cpp:575-578 (C++/SDK side)
  Evidence: The `class_<PyDbSnoopDxfFiler, ...>("SnoopDxfFiler")` chain at PyRxCore/PyDbFiler.cpp:393 binds `__getitem__` to `&PyDbSnoopDwgFiler::getitem` at PyRxCore/PyDbFiler.cpp:396 — the unrelated DWG filer's member (declared at PyRxCore/PyDbFiler.h:86, body at PyRxCore/PyDbFiler.cpp:383-386 returning the DWG filer's `m_list`) — instead of the DXF filer's own `boost::python::object getitem(int idx)` declared at PyRxCore/PyDbFiler.h:135 and defined at PyRxCore/PyDbFiler.cpp:575-578 (returning the DXF filer's `m_list` at PyRxCore/PyDbFiler.h:138). The sibling DWG chain at PyRxCore/PyDbFiler.cpp:16 correctly binds its own `PyDbSnoopDwgFiler::getitem`.
  Proposed fix: Change PyRxCore/PyDbFiler.cpp:396 to `.def("__getitem__", &PyDbSnoopDxfFiler::getitem, DS.ARGS({ "idx: int" }))`.
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyDbFiler.cpp:396 (binding side) vs pyrx/PyDb.pyi:26665 (pyi side) and PyRxCore/PyDbFiler.h:135 (C++/SDK side)
  Evidence: The `.pyi` declares `def __getitem__(self, /) -> object` at pyrx/PyDb.pyi:26665 with no index parameter, and the binding at PyRxCore/PyDbFiler.cpp:396 passes bare `DS.ARGS()`, which emits only `self` (PyRxCore/PyDocString.cpp:9-16). The C++ function `getitem(int idx)` at PyRxCore/PyDbFiler.h:135 (body at PyRxCore/PyDbFiler.cpp:575-578 returning `m_list[idx]`) requires a mandatory `int` argument at runtime, so the stub omits a required parameter.
  Proposed fix: Change the binding to `DS.ARGS({ "idx: int" })` and regenerate the `.pyi` as `def __getitem__(self, idx: int, /) -> object: ...`.
- [INFO] TEST_GAP — PyRxCore/PyDbFiler.cpp:393 (binding side) vs AI/Data/classes_without_tests.json:1679-1681 (C++/SDK side)
  Evidence: `PyDb.SnoopDxfFiler` is listed in AI/Data/classes_without_tests.json:1679-1681 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the findings above, the chain at PyRxCore/PyDbFiler.cpp:393-397 matches the `.pyi` slice at pyrx/PyDb.pyi:26664-26668 and the declarations at PyRxCore/PyDbFiler.h:98-101,134-135 (the `__reduce__` at pyrx/PyDb.pyi:26667 is generated stub boilerplate, not a separate `.def`): `init<>()` at PyRxCore/PyDbFiler.cpp:394 matches the default constructor at PyRxCore/PyDbFiler.h:101, and `buffer` at PyRxCore/PyDbFiler.cpp:395 returns `m_list` at PyRxCore/PyDbFiler.cpp:570-573. The `buffer`/`getitem` bodies make no SDK calls; they only return the wrapper's own `m_list`.
  Proposed fix: Add a CAD test exercising `SnoopDxfFiler()`, `buffer()`, and `__getitem__(idx)`.

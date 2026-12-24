---
module: PyDb
class: SnoopDwgFiler
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:26658
binding: PyRxCore/PyDbFiler.cpp:12
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbFiler.cpp:13 (binding side) vs pyrx/PyDb.pyi:26660 (pyi side) and PyRxCore/PyDbFiler.h:20 (C++/SDK side)
  Evidence: The binding registers `.def(init<>())` at PyRxCore/PyDbFiler.cpp:13 for `PyDbSnoopDwgFiler()` at PyRxCore/PyDbFiler.h:20 (body at PyRxCore/PyDbFiler.cpp:20-22, leaving `m_filerType` at its `AcDb::kCopyFiler` default, PyRxCore/PyDbFiler.h:90), but the `.pyi` declares only the single `__init__(self, filerType: PyDb.FilerType, /)` at pyrx/PyDb.pyi:26660 for the 1-argument `init<AcDb::FilerType>` at PyRxCore/PyDbFiler.cpp:14 (name/type matching `DS.ARGS({ "filerType: PyDb.FilerType" })` and the body at PyRxCore/PyDbFiler.cpp:24-27). The zero-argument form is therefore callable at runtime but absent from the stub.
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyDb.pyi:26660, or remove `init<>()` at PyRxCore/PyDbFiler.cpp:13 if the default constructor is not intended to be exposed.
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyDbFiler.cpp:16 (binding side) vs pyrx/PyDb.pyi:26659 (pyi side) and PyRxCore/PyDbFiler.h:86 (C++/SDK side)
  Evidence: The `.pyi` declares `def __getitem__(self, /) -> object` at pyrx/PyDb.pyi:26659 with no index parameter, but the binding at PyRxCore/PyDbFiler.cpp:16 forwards to `boost::python::object getitem(int idx)` at PyRxCore/PyDbFiler.h:86 (body at PyRxCore/PyDbFiler.cpp:383-386 returning `m_list[idx]`), so a required `int` argument is mandatory at runtime. The `DS.ARGS()` call at PyRxCore/PyDbFiler.cpp:16 supplies no argument name/type, which is why the generated stub omits it.
  Proposed fix: Change the binding to `.def("__getitem__", &PyDbSnoopDwgFiler::getitem, DS.ARGS({ "idx: int" }))` and regenerate the `.pyi` as `def __getitem__(self, idx: int, /) -> object: ...`.
- [INFO] TEST_GAP — PyRxCore/PyDbFiler.cpp:12 (binding side) vs AI/Data/classes_without_tests.json:1674-1677 (C++/SDK side)
  Evidence: `PyDb.SnoopDwgFiler` is listed in AI/Data/classes_without_tests.json:1674-1677 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the findings above, the chain at PyRxCore/PyDbFiler.cpp:12-17 matches the `.pyi` slice at pyrx/PyDb.pyi:26658-26662 and the declarations at PyRxCore/PyDbFiler.h:17-21,85-86 (the `__reduce__` at pyrx/PyDb.pyi:26661 is generated stub boilerplate, not a separate `.def`): `buffer` at PyRxCore/PyDbFiler.cpp:15 returns `m_list` at PyRxCore/PyDbFiler.cpp:378-381, and the 1-argument constructor forwards `ft` to `m_filerType` at PyRxCore/PyDbFiler.cpp:24-27, matching `AcDb::FilerType` at M:\Dev\ArxSdk\ARX2027\inc\acdb.h:487-488.
  Proposed fix: Add a CAD test exercising `SnoopDwgFiler()` and `SnoopDwgFiler(filerType)`, `buffer()`, and `__getitem__(idx)`.

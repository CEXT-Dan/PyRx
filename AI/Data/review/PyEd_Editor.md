---
module: PyEd
class: Editor
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:1536
binding: PyRxCore/PyAcEditor.cpp:348
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcEditor.cpp:367-372 (binding side) vs PyRxCore/PyAcEditor.cpp:656 (C++/SDK side)
  Evidence: `.def("entSel", ...)` overloads at PyRxCore/PyAcEditor.cpp:367-372 bind single-class overloads to `entSelFilter` (PyRxCore/PyAcEditor.cpp:628), which accepts a pick when `id.m_id.objectClass()->isDerivedFrom(desc)`, and list overloads to `entSelFilterList` (PyRxCore/PyAcEditor.cpp:656), which accepts only when `_set.contains(id.m_id.objectClass())` (exact pointer equality). The `.pyi` presents the two forms as equivalent filters (pyrx/PyEd.pyi:1599-1619 vs pyrx/PyEd.pyi:1620-1640), so e.g. `entSel(prompt, [PyDb.Entity])` rejects every concrete entity that `entSel(prompt, PyDb.Entity)` accepts, returning `eRejected`.
  Proposed fix: Make `entSelFilterList` use derived-inclusive matching, e.g. accept when any `desc` in `descs` satisfies `id.m_id.objectClass()->isDerivedFrom(desc)`, instead of exact set membership.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcEditor.cpp:427 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acedads.h:133 (C++/SDK side)
  Evidence: `.def("selectImplied", ...)` at PyRxCore/PyAcEditor.cpp:427 binds `PyAcEditor::selectImplied` (PyRxCore/PyAcEditor.cpp:922-928), which initializes `resbuf* resbufPtr = nullptr`, calls `acedSSGetFirst(0L, &resbufPtr)`, then unconditionally dereferences `resbufPtr->resval.rlname` at PyRxCore/PyAcEditor.cpp:928 without checking the returned status or `resbufPtr != nullptr`. The SDK declares `int acedSSGetFirst(struct resbuf** gset, struct resbuf** pset)` at M:\Dev\ArxSdk\ARX2027\inc\acedads.h:133, so a non-normal result leaves the output null and the dereference crashes.
  Proposed fix: Guard `stat != Acad::PromptStatus::eNormal || resbufPtr == nullptr` and return `(stat, PyEdSelectionSet{ads_name{0L}})` via `makeSelectionResult` with a null `ads_name` instead of dereferencing `resbufPtr`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcEditor.cpp:362 (binding side) vs PyRxCore/PyAcEditor.cpp:606-610 (C++/SDK side)
  Evidence: `.def("getString", &PyAcEditor::getString4, ...)` at PyRxCore/PyAcEditor.cpp:362 binds `getString4` (PyRxCore/PyAcEditor.cpp:599-612); when `condition` has `PromptCondition::eNoEmpty` it returns `Acad::PromptStatus::eRejected` whenever `sval.empty()`, regardless of the `stat` returned by `acedGetFullString` at PyRxCore/PyAcEditor.cpp:604. A cancel/error with an empty result therefore becomes `eRejected` when `eNoEmpty` is set. Contrast `getInteger2` at PyRxCore/PyAcEditor.cpp:497-508, which only rejects on range/non-integer input when `stat == Acad::PromptStatus::eNormal`.
  Proposed fix: Apply the `eNoEmpty` rejection only when `stat == Acad::PromptStatus::eNormal`, returning the SDK status unchanged otherwise.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcEditor.h:61-62 (binding side) vs M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\arxport\inc\udocapi.h:41-42 (C++/SDK side)
  Evidence: `PyAcEditor.h:61-62` declares `nEntSelPEx1`/`nEntSelPEx2` with `int uTransSpaceFlag`, and the `.pyi` follows with `flags: int` (pyrx/PyEd.pyi:2039-2050), but the SDK signature declares `unsigned int uTransSpaceFlag` (M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\arxport\inc\udocapi.h:41-42), matching the local prototype at PyRxCore/PyAcEditor.cpp:22-30 and the internal helper at PyRxCore/PyAcEditor.cpp:738. A negative Python `flags` value silently wraps to a large unsigned value at the call at PyRxCore/PyAcEditor.cpp:752.
  Proposed fix: Change `nEntSelPEx1`/`nEntSelPEx2` in PyRxCore/PyAcEditor.h:61-62 to `unsigned int uTransSpaceFlag` (or reject negative values at the binding), and regenerate the `.pyi`.

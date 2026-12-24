---
module: PyDb
class: Helix
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:18329
binding: PyRxCore/PyDbSpline.cpp:565
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbSpline.cpp:594 (binding side) vs PyRxCore/PyDbSpline.cpp:753-756 (C++/SDK side)
  Evidence: pyi says `className() -> str` at pyrx/PyDb.pyi:18340 and the `.def("className", &PyDbHelix::className)` at PyRxCore/PyDbSpline.cpp:594 binds `PyDbHelix::className`, but the body at PyRxCore/PyDbSpline.cpp:753-756 returns `"AcDbSpline"` — identical to the base-class `PyDbSpline::className` at PyRxCore/PyDbSpline.cpp:532-535. The wrapper is for `AcDbHelix` (PyRxCore/PyDbSpline.h:105; default ctor creates `new AcDbHelix()` at PyRxCore/PyDbSpline.cpp:608-610; `desc()` uses `AcDbHelix::desc()` at PyRxCore/PyDbSpline.cpp:758-760), and the SDK class is `AcDbHelix` at M:\Dev\ArxSdk\ARX2025\inc\dbhelix.h:38, so `Helix.className()` misreports the base class.
  Proposed fix: Change the return in `PyDbHelix::className` at PyRxCore/PyDbSpline.cpp:755 to `"AcDbHelix"`.
- [WARNING] OVERLOAD — PyRxCore/PyDbSpline.cpp:566 (binding side) vs pyrx/PyDb.pyi:18330-18332 (pyi side)
  Evidence: `.def` has three inits at PyRxCore/PyDbSpline.cpp:566-568 — `init<>()`, `init<const PyDbObjectId&>()`, and `init<const PyDbObjectId&, AcDb::OpenMode>` — backed by `PyDbHelix()` at PyRxCore/PyDbSpline.h:108 (creating `new AcDbHelix()` at PyRxCore/PyDbSpline.cpp:608-610), but pyi has only one `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, /)` with `id` required, so the no-arg overload is not represented (the one-arg form is covered by the `mode` default).
  Proposed fix: Add an `@overload def __init__(self, /) -> None: ...` to the `Helix` stub (regenerate the pyi) so the stub overload set matches the three `init<>` bindings.

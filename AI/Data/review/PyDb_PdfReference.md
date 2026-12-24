---
module: PyDb
class: PdfReference
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:22435
binding: PyRxCore/PyDbUnderlayReference.cpp:598
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbUnderlayReference.cpp:599-601 (binding side) vs pyrx/PyDb.pyi:22436 (C++/SDK side)
  Evidence: Binding and header (PyRxCore/PyDbUnderlayReference.h:158-161) expose three `__init__` arities `{0, 1, 2}`: `init<>()`, `init<const PyDbObjectId&>()`, `init<const PyDbObjectId&, AcDb::OpenMode>`, with bodies at PyRxCore/PyDbUnderlayReference.cpp:609-627 (default construction via `new AcDbPdfReference()`, matching the SDK default constructor at M:\Dev\ArxSdk\ARX2028\inc\dbunderlayref.h:342; the `(id, mode)` form opens via `openAcDbObject<AcDbPdfReference>(id, mode)` in the correct order). The `.pyi` exposes only a single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, /)`, omitting the no-argument constructor and requiring `id`. The `mode` default on the 2-argument binding at PyRxCore/PyDbUnderlayReference.cpp:601 is only a `DS.ARGS` doc string (no `arg()` default); a 1-argument call dispatches via `init<const PyDbObjectId&>()` at PyRxCore/PyDbUnderlayReference.cpp:600, whose constructor delegates to `kForRead` at PyRxCore/PyDbUnderlayReference.cpp:624-627. The remaining bindings match across layers: static `className` returns `"AcDbPdfReference"` (PyRxCore/PyDbUnderlayReference.cpp:629-632), `desc` forwards to `AcDbPdfReference::desc()` (PyRxCore/PyDbUnderlayReference.cpp:634-637), and `cloneFrom`/`cast` use the correct `PyDbPdfReference`/`AcDbPdfReference` pair (PyRxCore/PyDbUnderlayReference.cpp:639-647) for the `.pyi` statics at pyrx/PyDb.pyi:22443-22449.
  Proposed fix: Expand the `.pyi` to three `@overload` `__init__` forms — `()`, `(id)`, `(id, mode)` — with no default on `mode` in the 3-argument form, matching the binding/header arity set, or remove `init<>()` at PyRxCore/PyDbUnderlayReference.cpp:599 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbUnderlayReference.cpp:598 (binding side) vs AI/Data/classes_without_tests.json:1534-1537 (C++/SDK side)
  Evidence: `PyDb.PdfReference` is listed in `AI/Data/classes_without_tests.json:1534-1537` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test constructing a `PdfReference()` and opening one by `ObjectId` with and without `OpenMode`, and round-tripping the static `desc`/`className`/`cast`/`cloneFrom`.

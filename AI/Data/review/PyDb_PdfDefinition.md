---
module: PyDb
class: PdfDefinition
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:22411
binding: PyRxCore/PyDbUnderlayReference.cpp:525
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbUnderlayReference.cpp:526-528 (binding side) vs pyrx/PyDb.pyi:22412 (C++/SDK side)
  Evidence: Binding and header (PyRxCore/PyDbUnderlayReference.h:136-139) expose three `__init__` arities `{0, 1, 2}`: `init<>()`, `init<const PyDbObjectId&>()`, `init<const PyDbObjectId&, AcDb::OpenMode>`, with bodies at PyRxCore/PyDbUnderlayReference.cpp:545-558 (default construction via `new AcDbPdfDefinition()`, matching the SDK default constructor at M:\Dev\ArxSdk\ARX2028\inc\dbunderlaydef.h:228; the `(id, mode)` form opens via `openAcDbObject<AcDbPdfDefinition>(id, mode)` in the correct order). The `.pyi` exposes only a single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, /)`, omitting the no-argument constructor and requiring `id`. The `mode` default on the 2-argument binding at PyRxCore/PyDbUnderlayReference.cpp:528 is only a `DS.ARGS` doc string (no `arg()` default); a 1-argument call dispatches via `init<const PyDbObjectId&>()` at PyRxCore/PyDbUnderlayReference.cpp:527, whose constructor delegates to `kForRead` at PyRxCore/PyDbUnderlayReference.cpp:560-562. The remaining bindings match across layers: static `className` returns `"AcDbPdfDefinition"` (PyRxCore/PyDbUnderlayReference.cpp:565-568), `desc` forwards to `AcDbPdfDefinition::desc()` (PyRxCore/PyDbUnderlayReference.cpp:570-573), and `cloneFrom`/`cast` use the correct `PyDbPdfDefinition`/`AcDbPdfDefinition` pair (PyRxCore/PyDbUnderlayReference.cpp:575-583) for the `.pyi` statics at pyrx/PyDb.pyi:22418-22433.
  Proposed fix: Expand the `.pyi` to three `@overload` `__init__` forms — `()`, `(id)`, `(id, mode)` — with no default on `mode` in the 3-argument form, matching the binding/header arity set, or remove `init<>()` at PyRxCore/PyDbUnderlayReference.cpp:526 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbUnderlayReference.cpp:525 (binding side) vs AI/Data/classes_without_tests.json:1532 (C++/SDK side)
  Evidence: `PyDb.PdfDefinition` is listed in `AI/Data/classes_without_tests.json:1530-1533` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test constructing a `PdfDefinition()` and opening one by `ObjectId` with and without `OpenMode`, and round-tripping the static `desc`/`className`/`cast`/`cloneFrom`.

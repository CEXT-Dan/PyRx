---
module: PyDb
class: PlaceHolder
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:22459
binding: PyRxCore/PyDbObject.cpp:1148
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbObject.cpp:1149-1151 (binding side) vs pyrx/PyDb.pyi:22460-22462 (C++/SDK side)
  Evidence: Binding and header (PyRxCore/PyDbObject.h:158-160) expose three `__init__` arities `{0, 1, 2}`: `init<>()`, `init<const PyDbObjectId&>()`, `init<const PyDbObjectId&, AcDb::OpenMode>`, with bodies at PyRxCore/PyDbObject.cpp:1159-1172 (default construction via `new AcDbPlaceHolder()`, matching the SDK default constructor at M:\Dev\ArxSdk\ARX2027\inc\dbplhldr.h:23; the `(id, mode)` form opens via `openAcDbObject<AcDbPlaceHolder>(id, mode)` in the correct order). The `.pyi` exposes only a single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, /)`, omitting the no-argument constructor and requiring `id`. The `mode` default on the 2-argument binding at PyRxCore/PyDbObject.cpp:1151 is only a `DS.ARGS` doc string (no `arg()` default); a 1-argument call dispatches via `init<const PyDbObjectId&>()` at PyRxCore/PyDbObject.cpp:1150, whose constructor delegates to `openAcDbObject` with the `kForRead` default at PyRxCore/PyDbObjectId.h:55. The remaining bindings match across layers: static `className` returns `"AcDbPlaceHolder"` (PyRxCore/PyDbObject.cpp:1179-1182), `desc` forwards to `AcDbPlaceHolder::desc()` (PyRxCore/PyDbObject.cpp:1184-1187), and `cloneFrom`/`cast` use the correct `PyDbPlaceHolder`/`AcDbPlaceHolder` pair (PyRxCore/PyDbObject.cpp:1189-1197) for the `.pyi` statics at pyrx/PyDb.pyi:22465-22479.
  Proposed fix: Expand the `.pyi` to three `@overload` `__init__` forms — `()`, `(id)`, `(id, mode)` — with no default on `mode` in the 3-argument form, matching the binding/header arity set, or remove `init<>()` at PyRxCore/PyDbObject.cpp:1149 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbObject.cpp:1148 (binding side) vs AI/Data/classes_without_tests.json:1539-1541 (C++/SDK side)
  Evidence: `PyDb.PlaceHolder` is listed in `AI/Data/classes_without_tests.json:1539-1541` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test constructing a `PlaceHolder()` and opening one by `ObjectId` with and without `OpenMode`, and round-tripping the static `desc`/`className`/`cast`/`cloneFrom`.

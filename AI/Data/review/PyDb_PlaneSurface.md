---
module: PyDb
class: PlaneSurface
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:22486
binding: PyRxCore/PyDbSurface.cpp:462
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbSurface.cpp:463 (binding side) vs pyrx/PyDb.pyi:22487-22493 (C++/SDK side)
  Evidence: `.def(init<>())` at PyRxCore/PyDbSurface.cpp:463 binds `PyDbPlaneSurface()` declared at PyRxCore/PyDbSurface.h:137, whose body at PyRxCore/PyDbSurface.cpp:474-477 allocates `new AcDbPlaneSurface()`, matching the SDK default constructor `AcDbPlaneSurface()` at M:\Dev\ArxSdk\ARX2027\inc\dbplanesurf.h:29. The `.pyi` declares only the single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, erased: bool = False, /)` at pyrx/PyDb.pyi:22487-22493, which requires `id` (the 1- to 3-argument inits at PyRxCore/PyDbSurface.cpp:464-466 are covered by that defaulted signature, whose defaults match `openAcDbObject` at PyRxCore/PyDbObjectId.h:55 and the `DS.ARGS` at PyRxCore/PyDbSurface.cpp:466).
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyDb.pyi:22487-22493, or remove `init<>()` at PyRxCore/PyDbSurface.cpp:463 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbSurface.cpp:462 (binding side) vs AI/Data/classes_without_tests.json:1542-1545 (C++/SDK side)
  Evidence: `PyDb.PlaneSurface` is listed in `AI/Data/classes_without_tests.json:1542-1545` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the finding above, the remaining bindings in the chain at PyRxCore/PyDbSurface.cpp:462-471 match pyrx/PyDb.pyi:22486-22510 and the declarations at PyRxCore/PyDbSurface.h:134-149, with the constructors at PyRxCore/PyDbSurface.cpp:474-497 forwarding to `AcDbPlaneSurface` via `openAcDbObject<AcDbPlaneSurface>` and `className`/`desc`/`cloneFrom`/`cast` at PyRxCore/PyDbSurface.cpp:499-517 forwarding to `AcDbPlaneSurface` (SDK class at M:\Dev\ArxSdk\ARX2027\inc\dbplanesurf.h:26, `desc()` via `GEOMENT_DECLARE_MEMBERS` at M:\Dev\ArxSdk\ARX2027\inc\dbplanesurf.h:31).
  Proposed fix: Add a CAD test exercising `PlaneSurface()`, `PlaneSurface(id)` / `PlaneSurface(id, mode, erased)`, and the static `className`/`desc`/`cloneFrom`/`cast`.

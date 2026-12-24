---
module: PyDb
class: NurbSurface
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:21674
binding: PyRxCore/PyDbSurface.cpp:393
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbSurface.cpp:394 (binding side) vs pyrx/PyDb.pyi:21675-21681 (C++/SDK side)
  Evidence: `.def(init<>())` at PyRxCore/PyDbSurface.cpp:394 binds `PyDbNurbSurface()` declared at PyRxCore/PyDbSurface.h:116, whose body at PyRxCore/PyDbSurface.cpp:405-408 allocates `new AcDbNurbSurface()`, matching the SDK default constructor at M:\Dev\ArxSdk\ARX2027\inc\dbnurbsurf.h:29. The `.pyi` declares only the single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, erased: bool = False, /)` at pyrx/PyDb.pyi:21675-21681, which requires `id` (the 1- to 3-argument inits at PyRxCore/PyDbSurface.cpp:395-397 are covered by that defaulted signature, whose defaults match `openAcDbObject` at PyRxCore/PyDbObjectId.h:55 and the `DS.ARGS` at PyRxCore/PyDbSurface.cpp:397).
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyDb.pyi:21675-21681, or remove `init<>()` at PyRxCore/PyDbSurface.cpp:394 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbSurface.cpp:393 (binding side) vs AI/Data/classes_without_tests.json:1486-1489 (C++/SDK side)
  Evidence: `PyDb.NurbSurface` is listed in `AI/Data/classes_without_tests.json:1486-1489` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the finding above, the remaining bindings in the chain at PyRxCore/PyDbSurface.cpp:393-402 match pyrx/PyDb.pyi:21674-21698 and the declarations at PyRxCore/PyDbSurface.h:113-128, with the constructors at PyRxCore/PyDbSurface.cpp:405-428 forwarding to `AcDbNurbSurface` via `openAcDbObject<AcDbNurbSurface>` and `className`/`desc`/`cloneFrom`/`cast` at PyRxCore/PyDbSurface.cpp:430-448 forwarding to `AcDbNurbSurface` (SDK class at M:\Dev\ArxSdk\ARX2027\inc\dbnurbsurf.h:25, `desc()` via `GEOMENT_DECLARE_MEMBERS` at M:\Dev\ArxSdk\ARX2027\inc\dbnurbsurf.h:37).
  Proposed fix: Add a CAD test exercising `NurbSurface()`, `NurbSurface(id)` / `NurbSurface(id, mode, erased)`, and the static `className`/`desc`/`cloneFrom`/`cast`.

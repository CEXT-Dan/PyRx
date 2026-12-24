---
module: PyDb
class: LoftedSurface
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:20269
binding: PyRxCore/PyDbSurface.cpp:323
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbSurface.cpp:324 (binding side) vs pyrx/PyDb.pyi:20270-20276 (C++/SDK side)
  Evidence: `.def(init<>())` at PyRxCore/PyDbSurface.cpp:324 binds `PyDbLoftedSurface()` declared at PyRxCore/PyDbSurface.h:95, whose body at PyRxCore/PyDbSurface.cpp:335-338 allocates `new AcDbLoftedSurface()`, matching the SDK default constructor `AcDbLoftedSurface()` at M:\Dev\ArxSdk\ARX2024\inc\dbloftedsurf.h:34. The `.pyi` declares only the single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, erased: bool = False, /)` at pyrx/PyDb.pyi:20270-20276, which requires `id` (the 1- to 3-argument inits at PyRxCore/PyDbSurface.cpp:325-327 are covered by that defaulted signature).
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyDb.pyi:20270-20276, or remove `init<>()` at PyRxCore/PyDbSurface.cpp:324 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbSurface.cpp:323 (binding side) vs AI/Data/classes_without_tests.json:1462-1465 (C++/SDK side)
  Evidence: `PyDb.LoftedSurface` is listed in `AI/Data/classes_without_tests.json:1462-1465` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the finding above, the remaining bindings in the chain at PyRxCore/PyDbSurface.cpp:323-332 match pyrx/PyDb.pyi:20269-20293 and the declarations at PyRxCore/PyDbSurface.h:92-107, with the constructors at PyRxCore/PyDbSurface.cpp:335-358 forwarding to `AcDbLoftedSurface` via `openAcDbObject<AcDbLoftedSurface>` and `className`/`desc`/`cloneFrom`/`cast` at PyRxCore/PyDbSurface.cpp:360-378 forwarding to `AcDbLoftedSurface` (SDK class at M:\Dev\ArxSdk\ARX2024\inc\dbloftedsurf.h:28).
  Proposed fix: Add a CAD test exercising `LoftedSurface()`, `LoftedSurface(id)` / `LoftedSurface(id, mode, erased)`, and the static `className`/`desc`/`cloneFrom`/`cast`.

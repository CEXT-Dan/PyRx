---
module: PyDb
class: ExtrudedSurface
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:15277
binding: PyRxCore/PyDbSurface.cpp:254
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbSurface.cpp:255,266-268 (binding side) vs PyRxCore/PyDbSurface.h:74 and M:\Dev\ArxSdk\ARX2024\inc\dbextrudedsurf.h:33 (C++/SDK side)
  Evidence: `.def(init<>())` at PyRxCore/PyDbSurface.cpp:255 binds `PyDbExtrudedSurface()` declared at PyRxCore/PyDbSurface.h:74, but the body at PyRxCore/PyDbSurface.cpp:266-268 allocates `new AcDbSurface()` instead of `new AcDbExtrudedSurface()`. The SDK default constructor is `AcDbExtrudedSurface()` at M:\Dev\ArxSdk\ARX2024\inc\dbextrudedsurf.h:33, and sibling wrappers allocate their own type (e.g. `new AcDbLoftedSurface()` at PyRxCore/PyDbSurface.cpp:336). A default-constructed instance therefore holds a plain `AcDbSurface`, and `impObj()` at PyRxCore/PyDbSurface.cpp:311-315 `static_cast`s it to `AcDbExtrudedSurface*`.
  Proposed fix: Change PyRxCore/PyDbSurface.cpp:267 to `PyDbSurface(new AcDbExtrudedSurface(), true)`.
- [WARNING] OVERLOAD — PyRxCore/PyDbSurface.cpp:255 (binding side) vs pyrx/PyDb.pyi:15278-15284 (C++/SDK side)
  Evidence: `.def(init<>())` at PyRxCore/PyDbSurface.cpp:255 binds a zero-argument constructor whose body at PyRxCore/PyDbSurface.cpp:266-269 matches the SDK default constructor at M:\Dev\ArxSdk\ARX2024\inc\dbextrudedsurf.h:33, but the `.pyi` declares only the single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, erased: bool = False, /)` at pyrx/PyDb.pyi:15278-15284, which requires `id` (the 1- to 3-argument inits at PyRxCore/PyDbSurface.cpp:256-258 are covered by that defaulted signature).
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyDb.pyi:15278-15284, or remove `init<>()` at PyRxCore/PyDbSurface.cpp:255 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbSurface.cpp:254 (binding side) vs AI/Data/classes_without_tests.json:1310-1313 (C++/SDK side)
  Evidence: `PyDb.ExtrudedSurface` is listed in `AI/Data/classes_without_tests.json:1310-1313` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the findings above, the remaining bindings in the chain at PyRxCore/PyDbSurface.cpp:254-263 match pyrx/PyDb.pyi:15277-15302 and the declarations at PyRxCore/PyDbSurface.h:71-86, with `className`/`desc`/`cloneFrom`/`cast` forwarding to `AcDbExtrudedSurface` at PyRxCore/PyDbSurface.cpp:291-309.
  Proposed fix: Add a CAD test exercising `ExtrudedSurface()` (after the wrong-type fix), `ExtrudedSurface(id)` / `ExtrudedSurface(id, mode, erased)`, and the static `className`/`desc`/`cloneFrom`/`cast`.

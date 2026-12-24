---
module: PyDb
class: RevolvedSurface
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:25727
binding: PyRxCore/PyDbSurface.cpp:532
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbSurface.cpp:569-572 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbrevolvedsurf.h:26 (C++/SDK side)
  Evidence: `.def("className", &PyDbRevolvedSurface::className, ...)` at PyRxCore/PyDbSurface.cpp:537 binds `PyDbRevolvedSurface::className()` declared at PyRxCore/PyDbSurface.h:164, but the body at PyRxCore/PyDbSurface.cpp:569-572 returns `"AcDbPlaneSurface"` instead of `"AcDbRevolvedSurface"`. The SDK class is `AcDbRevolvedSurface` at M:\Dev\ArxSdk\ARX2027\inc\dbrevolvedsurf.h:26, and the sibling functions correctly use it: the default constructor allocates `new AcDbRevolvedSurface()` at PyRxCore/PyDbSurface.cpp:545, `desc()` uses `AcDbRevolvedSurface::desc()` at PyRxCore/PyDbSurface.cpp:576, and `cloneFrom()` forwards to `AcDbRevolvedSurface` at PyRxCore/PyDbSurface.cpp:581. The returned string is the `PyDbPlaneSurface::className()` value at PyRxCore/PyDbSurface.cpp:499-502, copied into the wrong wrapper.
  Proposed fix: Change PyRxCore/PyDbSurface.cpp:571 to `return "AcDbRevolvedSurface";`.
- [WARNING] OVERLOAD — PyRxCore/PyDbSurface.cpp:533 (binding side) vs pyrx/PyDb.pyi:25728-25734 (C++/SDK side)
  Evidence: `.def(init<>())` at PyRxCore/PyDbSurface.cpp:533 binds `PyDbRevolvedSurface()` declared at PyRxCore/PyDbSurface.h:158, whose body at PyRxCore/PyDbSurface.cpp:544-547 allocates `new AcDbRevolvedSurface()`, matching the SDK default constructor `AcDbRevolvedSurface()` at M:\Dev\ArxSdk\ARX2027\inc\dbrevolvedsurf.h:33. The `.pyi` declares only the single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, erased: bool = False, /)` at pyrx/PyDb.pyi:25728-25734, which requires `id` (the 1- to 3-argument inits at PyRxCore/PyDbSurface.cpp:534-536 are covered by that defaulted signature, whose defaults match `openAcDbObject` at PyRxCore/PyDbObjectId.h:55 and the `DS.ARGS` at PyRxCore/PyDbSurface.cpp:536).
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyDb.pyi:25728-25734, or remove `init<>()` at PyRxCore/PyDbSurface.cpp:533 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbSurface.cpp:532 (binding side) vs AI/Data/classes_without_tests.json:1646-1649 (C++/SDK side)
  Evidence: `PyDb.RevolvedSurface` is listed in `AI/Data/classes_without_tests.json:1646-1649` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the findings above, the remaining bindings in the chain at PyRxCore/PyDbSurface.cpp:532-541 match pyrx/PyDb.pyi:25727-25752 and the declarations at PyRxCore/PyDbSurface.h:155-170, with the constructors at PyRxCore/PyDbSurface.cpp:544-567 forwarding to `AcDbRevolvedSurface` via `openAcDbObject<AcDbRevolvedSurface>` and `desc`/`cloneFrom`/`cast` at PyRxCore/PyDbSurface.cpp:574-587 forwarding to `AcDbRevolvedSurface` (SDK class at M:\Dev\ArxSdk\ARX2027\inc\dbrevolvedsurf.h:26, `desc()` via `GEOMENT_DECLARE_MEMBERS` at M:\Dev\ArxSdk\ARX2027\inc\dbrevolvedsurf.h:40).
  Proposed fix: Add a CAD test exercising `RevolvedSurface()`, `RevolvedSurface(id)` / `RevolvedSurface(id, mode, erased)`, and the static `className` (after the wrong-string fix) / `desc` / `cloneFrom` / `cast`.

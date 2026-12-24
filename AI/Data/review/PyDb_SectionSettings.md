---
module: PyDb
class: SectionSettings
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:26178
binding: PyRxCore/PyDbSection.cpp:136
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbSection.cpp:137 (binding side) vs pyrx/PyDb.pyi:26179-26185 (pyi side) and PyRxCore/PyDbSection.h:40 (C++/SDK side)
  Evidence: `.def(init<>())` at PyRxCore/PyDbSection.cpp:137 binds `PyDbSectionSettings()` declared at PyRxCore/PyDbSection.h:40, whose body at PyRxCore/PyDbSection.cpp:216-219 allocates `new AcDbSectionSettings()`, matching the SDK default constructor `AcDbSectionSettings()` at M:\Dev\ArxSdk\ARX2025\inc\DbSection.h:630. The `.pyi` declares only a single `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, erased: bool = False, /)`, which requires `id` (the 1- to 3-argument inits at PyRxCore/PyDbSection.cpp:138-140 are covered by that defaulted signature, whose defaults match `openAcDbObject` at PyRxCore/PyDbObjectId.h:55 and the `DS.ARGS` at PyRxCore/PyDbSection.cpp:140).
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyDb.pyi:26179-26185, or remove `init<>()` at PyRxCore/PyDbSection.cpp:137 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyDbSection.cpp:136 (binding side) vs AI/Data/classes_without_tests.json:1662-1665 (test inventory side)
  Evidence: `PyDb.SectionSettings` is listed in `AI/Data/classes_without_tests.json:1662-1665` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the finding above, the `class_<...>` chain at PyRxCore/PyDbSection.cpp:136-191 matches the `.pyi` slice at pyrx/PyDb.pyi:26178-26320 and the declarations at PyRxCore/PyDbSection.h:37-98: all 47 method bindings (including the `reset`/`reset2` overload pair at PyRxCore/PyDbSection.cpp:142-143 and the `*args` fallback at pyrx/PyDb.pyi:26254-26255, which is a generated stub, as is `__reduce__` at pyrx/PyDb.pyi:26189) forward in the correct order to the same-named `AcDbSectionSettings` members at M:\Dev\ArxSdk\ARX2025\inc\DbSection.h:640-1125, with no swapped arguments, wrong receivers, or return-type mismatches; the `SectionType`/`SectionGeometry`/`SectionGeneration` enums at PyRxCore/PyDbSection.cpp:192-213 also match the SDK enums at M:\Dev\ArxSdk\ARX2025\inc\DbSection.h:576-622.
  Proposed fix: Add a CAD test exercising `SectionSettings()`, `SectionSettings(id)` / `SectionSettings(id, mode, erased)`, `reset`/`reset(nSecType)`, the getters/setters (e.g. `currentSectionType`, `generationOptions`, `getSourceObjects`, `color`, `getHatchPattern`), and the static `className`/`desc`/`cloneFrom`/`cast`.

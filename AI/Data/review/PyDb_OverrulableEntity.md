---
module: PyDb
class: OverrulableEntity
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:22352
binding: PyRxCore/PyDbEnts.cpp:4630
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbEnts.cpp:4632-4634 (binding side) vs pyrx/PyDb.pyi:22353 (pyi side)
  Evidence: The binding registers four constructors, `init<>()` at PyRxCore/PyDbEnts.cpp:4631 and `init<const PyDbObjectId&>()`, `init<const PyDbObjectId&, AcDb::OpenMode>()`, and `init<const PyDbObjectId&, AcDb::OpenMode, bool>()` at PyRxCore/PyDbEnts.cpp:4632-4634, matching the declarations at PyRxCore/PyDbEnts.h:886-888 and the bodies at PyRxCore/PyDbEnts.cpp:4709-4721, and the `ctords` text at PyRxCore/PyDbEnts.cpp:4623-4627 documents all four forms. The `.pyi` declares only the no-argument `__init__(self, /)` at pyrx/PyDb.pyi:22353, with no `@overload` for the `ObjectId`, `ObjectId`+`OpenMode`, or `ObjectId`+`OpenMode`+`erased` forms (the `ctords` string is never passed to any `init`, so the generator cannot emit them). The other bindings in the chain at PyRxCore/PyDbEnts.cpp:4635-4669 match the `.pyi` slice at pyrx/PyDb.pyi:22355-22403, the declarations at PyRxCore/PyDbEnts.h:891-926, and the wrapper bodies at PyRxCore/PyDbEnts.cpp:4724-4938 forwarding to the same-named members of `PyRxOverrulableEntity` at PyRxCore/PyRxOverrulableEntity.h:105-137, with no swapped arguments or wrong receiver found.
  Proposed fix: Attach the overload text to the last constructor, e.g. `.def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords)))` at PyRxCore/PyDbEnts.cpp:4634, and add `@overload` `__init__` entries for `(id: PyDb.ObjectId)`, `(id: PyDb.ObjectId, mode: PyDb.OpenMode)`, and `(id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool)` alongside pyrx/PyDb.pyi:22353.

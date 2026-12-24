---
module: PyDb
class: RotatedDimension
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:25758
binding: PyRxCore/PyDbDimension.cpp:2524
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbDimension.cpp:2525-2530 (binding side) vs pyrx/PyDb.pyi:25845-25853 (C++/SDK side)
  Evidence: The `.pyi` declares `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool, /)` at pyrx/PyDb.pyi:25845-25853 and the `ctords` doc string lists the same overload at PyRxCore/PyDbDimension.cpp:2521, but the `class_<PyDbRotatedDimension>` chain binds only six `init<>` overloads at PyRxCore/PyDbDimension.cpp:2525-2530, ending with `init<const PyDbObjectId&, AcDb::OpenMode>` — there is no `init<const PyDbObjectId&, AcDb::OpenMode, bool>`. The wrapper constructor exists and forwards correctly: declared at PyRxCore/PyDbDimension.h:540 and implemented at PyRxCore/PyDbDimension.cpp:2572-2575 via `openAcDbObject<AcDbRotatedDimension>(id, mode, erased)`. The `*args` overload at pyrx/PyDb.pyi:25856 is a generated stub entry, not a separate binding.
  Proposed fix: Add `.def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 8300)))` after PyRxCore/PyDbDimension.cpp:2530 (moving the `DS.CTOR` from the previous last `init` to the new last one) and regenerate the `.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyDbDimension.cpp:2524 (binding side) vs AI/Data/classes_without_tests.json:1650-1653 (C++/SDK side)
  Evidence: `RotatedDimension` is listed in `AI/Data/classes_without_tests.json:1650-1653` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the missing binding above, the chain at PyRxCore/PyDbDimension.cpp:2524-2549 matches the `.pyi` slice at pyrx/PyDb.pyi:25758-25990 and the declarations at PyRxCore/PyDbDimension.h:533-580 (the `__reduce__` at pyrx/PyDb.pyi:25866 is a generated stub entry, not a separate `.def`), the `DS.ARGS` helpkeys 8300-8316 resolve to `acdbrotateddimension*` entries at pyrx/doc_utils/resources/docstrings.json:41525-41608, and the wrapper bodies at PyRxCore/PyDbDimension.cpp:2552-2704 forward each method in SDK order to `AcDbRotatedDimension` at M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:574-605, including `utf8_to_wstr(dimText).c_str()` and `styleId.m_id` for the dimension-style constructor and `PyThrowBadEs` for `Acad::ErrorStatus` setters.
  Proposed fix: Add a CAD test exercising construction from an `ObjectId` (including the `erased` form once bound) and the `xLine*`/`dimLinePoint`/`oblique`/`rotation`/`jogSymbol*` accessors on a `RotatedDimension`.

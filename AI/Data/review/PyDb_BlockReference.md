---
module: PyDb
class: BlockReference
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:4040
binding: PyRxCore/PyDbEnts.cpp:33
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEnts.cpp:314-322 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbdynblk.h:421 (C++/SDK side)
  Evidence: `.def("dynamicBlockTableRecord", ...)` at PyRxCore/PyDbEnts.cpp:69 binds the wrapper at PyRxCore/PyDbEnts.cpp:314-322, which throws `PyThrowBadEs(eNotThatKindOfClass)` when `!dyn.isDynamicBlock()` instead of returning the SDK result. SDK `AcDbDynBlockReference::dynamicBlockTableRecord()` at M:\Dev\ArxSdk\ARX2027\inc\dbdynblk.h:421 returns `AcDbObjectId::kNull` when the reference is not a dynamic block (doc at :412-420), and the `.pyi` at pyrx/PyDb.pyi:4229-4233 repeats that contract. The sibling `PyDbDynBlockReference::dynamicBlockTableRecord()` at PyRxCore/PyDbEnts.cpp:428-436 returns the SDK value directly with no such pre-check.
  Proposed fix: Remove the `!dyn.isDynamicBlock()` pre-check from `PyDbBlockReference::dynamicBlockTableRecord()` at PyRxCore/PyDbEnts.cpp:314-322 so a non-dynamic block reference returns `PyDbObjectId::kNull` as documented.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEnts.cpp:324-332 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbdynblk.h:441 (C++/SDK side)
  Evidence: `.def("anonymousBlockTableRecord", ...)` at PyRxCore/PyDbEnts.cpp:70 binds the wrapper at PyRxCore/PyDbEnts.cpp:324-332, which throws `PyThrowBadEs(eNotThatKindOfClass)` when `!dyn.isDynamicBlock()` instead of returning the SDK result. SDK `AcDbDynBlockReference::anonymousBlockTableRecord()` at M:\Dev\ArxSdk\ARX2027\inc\dbdynblk.h:441 returns `AcDbObjectId::kNull` if the reference is not a dynamic block or is not currently using an anonymous block (doc at :423-441), and the `.pyi` at pyrx/PyDb.pyi:4168-4176 repeats that contract. The sibling `PyDbDynBlockReference::anonymousBlockTableRecord()` at PyRxCore/PyDbEnts.cpp:433-436 returns the SDK value directly with no such pre-check.
  Proposed fix: Remove the `!dyn.isDynamicBlock()` pre-check from `PyDbBlockReference::anonymousBlockTableRecord()` at PyRxCore/PyDbEnts.cpp:324-332 so a non-dynamic block reference returns `PyDbObjectId::kNull` as documented.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEnts.cpp:334-340 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbdynblk.h:356-357 (C++/SDK side)
  Evidence: `.def("getBlockProperties", ...)` at PyRxCore/PyDbEnts.cpp:71 binds the wrapper at PyRxCore/PyDbEnts.cpp:334-348, which throws `PyThrowBadEs(eNotThatKindOfClass)` when `!dyn.isDynamicBlock()` instead of returning the SDK result. SDK `AcDbDynBlockReference::getBlockProperties(AcDbDynBlockReferencePropertyArray&)` at M:\Dev\ArxSdk\ARX2027\inc\dbdynblk.h:356-357 leaves the returned array empty when the block reference contains no dynamic property information (doc at :343-357), and the `.pyi` at pyrx/PyDb.pyi:4269-4273 repeats that contract. The sibling `PyDbDynBlockReference::getBlockProperties()` at PyRxCore/PyDbEnts.cpp:438-447 returns the (possibly empty) list directly with no such pre-check.
  Proposed fix: Remove the `!dyn.isDynamicBlock()` pre-check from `PyDbBlockReference::getBlockProperties()` at PyRxCore/PyDbEnts.cpp:334-348 so a non-dynamic block reference returns an empty list as documented.

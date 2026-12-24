---
module: PyDb
class: SoftPointerId
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:26674
binding: PyRxCore/PyDbObjectId.cpp:422
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbObjectId.cpp:433-448 (binding side) vs PyRxCore/PyDbObjectId.h:46,105-113 and M:\Dev\ArxSdk\ARX2027\inc\dbid.h:231-239,507-520,257-258 (C++/SDK side)
  Evidence: `PyDbSoftPointerId` declares its own `AcDbSoftPointerId m_id` at PyRxCore/PyDbObjectId.h:113, hiding `PyDbObjectId::m_id` (`AcDbObjectId`) at PyRxCore/PyDbObjectId.h:46. The `PyDbSoftPointerId(const PyDbObjectId& id)` constructor at PyRxCore/PyDbObjectId.cpp:433-436 initializes only the derived `m_id(id.m_id)` and leaves the base subobject default-constructed (null, cf. `AcDbObjectId::AcDbObjectId()` setting `mId = nullptr` at M:\Dev\ArxSdk\ARX2027\inc\dbid.h:257-258). Both assignment operators at PyRxCore/PyDbObjectId.cpp:438-448 likewise update only the derived `m_id`. All inherited `ObjectId` bindings (PyRxCore/PyDbObjectId.cpp:110-141, e.g. `isNull()` at PyRxCore/PyDbObjectId.cpp:193-196, `handle()`, `hash()`, and the comparison operators) read `PyDbObjectId::m_id`, so `SoftPointerId(nonNullId).isNull()` returns `true`, `handle()`/`hash()`/`==` use the null base value, and the `implicitly_convertible<PyDbSoftPointerId, PyDbObjectId>()` at PyRxCore/PyDbObjectId.cpp:426 slices only the null base subobject. The SDK counterpart `AcDbSoftPointerId(const AcDbObjectId& id) : AcDbObjectId(id)` at M:\Dev\ArxSdk\ARX2027\inc\dbid.h:507-508 uses single storage, and its assignment operators delegate to `AcDbObjectId::operator=` at M:\Dev\ArxSdk\ARX2027\inc\dbid.h:514-520.
  Proposed fix: Initialize the base subobject in the constructor (`: PyDbObjectId(id), m_id(id.m_id)`) and keep `PyDbObjectId::m_id` in sync in both assignment operators.
- [INFO] TEST_GAP — PyRxCore/PyDbObjectId.cpp:422 (binding side) vs AI/Data/classes_without_tests.json:1686-1689 (C++/SDK side)
  Evidence: `SoftPointerId` is listed in `AI/Data/classes_without_tests.json:1686-1689` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The `class_<PyDbSoftPointerId>` chain at PyRxCore/PyDbObjectId.cpp:422-426 otherwise matches `pyrx/PyDb.pyi:26674-26676` (two `init` overloads covering the single defaulted `__init__`, plus the stub-generated `__reduce__` also present on the un-pickled base `ObjectId` at pyrx/PyDb.pyi:21806) and the declarations at PyRxCore/PyDbObjectId.h:105-113.
  Proposed fix: Add a CAD test covering construction (default and from a non-null `ObjectId`) and the inherited `ObjectId` accessors (`isNull`, `handle`, `database`, equality, `hash`) on a non-null instance.

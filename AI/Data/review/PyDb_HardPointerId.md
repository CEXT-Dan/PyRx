---
module: PyDb
class: HardPointerId
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:17460
binding: PyRxCore/PyDbObjectId.cpp:356
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbObjectId.cpp:367-382 (binding side) vs PyRxCore/PyDbObjectId.h:46,77-86 and M:\Dev\ArxSdk\ARX2025\inc\dbid.h:208-212,453-454 (C++/SDK side)
  Evidence: `PyDbHardPointerId` declares its own `AcDbHardPointerId m_id` at PyRxCore/PyDbObjectId.h:85, hiding `PyDbObjectId::m_id` (`AcDbObjectId`) at PyRxCore/PyDbObjectId.h:46. The `PyDbHardPointerId(const PyDbObjectId&)` constructor at PyRxCore/PyDbObjectId.cpp:367-370 initializes only the derived `m_id(id.m_id)` and leaves the base subobject default-constructed (null, cf. `AcDbObjectId::AcDbObjectId()` setting `mId = nullptr` at M:\Dev\ArxSdk\ARX2025\inc\dbid.h:252-254). Both assignment operators at PyRxCore/PyDbObjectId.cpp:372-382 likewise update only the derived `m_id`. All inherited `ObjectId` bindings (PyRxCore/PyDbObjectId.cpp:110-141, e.g. `isNull()` at PyRxCore/PyDbObjectId.cpp:193-196, `handle()`, `hash()`, and the comparison operators) read `PyDbObjectId::m_id`, so `HardPointerId(nonNullId).isNull()` returns `true`, `handle()`/`hash()`/`==` use the null base value, and the `implicitly_convertible<PyDbHardPointerId, PyDbObjectId>()` at PyRxCore/PyDbObjectId.cpp:360 slices only the null base subobject. The SDK counterpart `AcDbHardPointerId(const AcDbObjectId&)` at M:\Dev\ArxSdk\ARX2025\inc\dbid.h:453-454 initializes its `AcDbObjectId` base from `id`, unlike the wrapper.
  Proposed fix: Initialize the base subobject in the constructor (`: PyDbObjectId(id), m_id(id.m_id)`) and keep `PyDbObjectId::m_id` in sync in both assignment operators.
- [INFO] TEST_GAP — PyRxCore/PyDbObjectId.cpp:356 (binding side) vs AI/Data/classes_without_tests.json:1382-1385 (C++/SDK side)
  Evidence: `HardPointerId` is listed in `AI/Data/classes_without_tests.json:1382-1385` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The `class_<PyDbHardPointerId>` chain at PyRxCore/PyDbObjectId.cpp:356-360 otherwise matches `pyrx/PyDb.pyi:17460-17462` (two `init` overloads covering the single defaulted `__init__`, plus the stub-generated `__reduce__` also present on the un-pickled base `ObjectId` at pyrx/PyDb.pyi:21806) and the declarations at PyRxCore/PyDbObjectId.h:77-86.
  Proposed fix: Add a CAD test covering construction (default and from a non-null `ObjectId`) and the inherited `ObjectId` accessors (`isNull`, `handle`, `database`, equality, `hash`) on a non-null instance.

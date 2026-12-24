---
module: PyDb
class: HardOwnershipId
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:17456
binding: PyRxCore/PyDbObjectId.cpp:389
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbObjectId.cpp:400-415 (wrapper side) vs PyRxCore/PyDbObjectId.h:46,99 (C++ side) and M:\Dev\ArxSdk\ARX2027\inc\dbid.h:358-359,366-372 (SDK side)
  Evidence: `.pyi` says `__init__(self, id: PyDb.ObjectId = PyDb.ObjectId.kNull)` at pyrx/PyDb.pyi:17457 and the binding exposes `init<const PyDbObjectId&>` at PyRxCore/PyDbObjectId.cpp:391, but `PyDbHardOwnershipId::PyDbHardOwnershipId(const PyDbObjectId& id) : m_id(id.m_id)` at PyRxCore/PyDbObjectId.cpp:400-403 initializes only the derived shadowing member `AcDbHardOwnershipId m_id` (PyRxCore/PyDbObjectId.h:99); the base `PyDbObjectId::m_id` (PyRxCore/PyDbObjectId.h:46) is default-constructed, i.e. null. All inherited `ObjectId` methods operate on the base member (e.g. `isNull` PyRxCore/PyDbObjectId.cpp:193-196, `handle` PyRxCore/PyDbObjectId.cpp:239-242, `repr`/`hash` PyRxCore/PyDbObjectId.cpp:249-252,279-282), and `implicitly_convertible<PyDbHardOwnershipId, PyDbObjectId>()` at PyRxCore/PyDbObjectId.cpp:393 exposes that base subobject, so `HardOwnershipId(nonNullId)` behaves as null through every inherited accessor/conversion. Both `operator=` overloads at PyRxCore/PyDbObjectId.cpp:405-415 have the same defect. The SDK has single storage: `AcDbHardOwnershipId(const AcDbObjectId& id) : AcDbObjectId(id)` and `operator=` delegates to `AcDbObjectId::operator=` (M:\Dev\ArxSdk\ARX2027\inc\dbid.h:358-359,366-372).
  Proposed fix: Initialize the base subobject in the constructor (`PyDbHardOwnershipId(const PyDbObjectId& id) : PyDbObjectId(id), m_id(id.m_id)`) and assign the base `m_id` in both `operator=` overloads, or preferably remove the shadowing derived `m_id` and use the base storage only, mirroring the SDK.
- [INFO] TEST_GAP — PyRxCore/PyDbObjectId.cpp:389 (binding side) vs AI/Data/classes_without_tests.json:1378-1381 (test inventory side)
  Evidence: `HardOwnershipId` is listed in `classes_without_tests.json` with no test coverage; this is context only and not a defect by itself.
  Proposed fix: Add a CAD test constructing `HardOwnershipId` from a non-null `ObjectId` and asserting inherited accessors (`isNull`, `handle`, `repr`/`hash`) reflect the passed id, which would catch the BLOCKER above.

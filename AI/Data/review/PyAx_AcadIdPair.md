---
module: PyAx
class: AcadIdPair
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3911
binding: PyRxCore/PyAcadObject.cpp:3379
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:3379 (binding side) vs AI/Data/classes_without_tests.json:154-157 (test inventory side)
  Evidence: `PyAx.AcadIdPair` is listed in `AI/Data/classes_without_tests.json:154-157` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `class_<PyAcadIdPair>("AcadIdPair", boost::python::no_init)` at PyRxCore/PyAcadObject.cpp:3379 matches the raising `__init__` at pyrx/PyAx.pyi:3912-3916 and the declaration at PyRxCore/PyAcadObject.h:807-819; `isCloned`/`isOwnerXlated`/`isPrimary` at PyRxCore/PyAcadObject.cpp:3380-3382 match `-> bool` at pyrx/PyAx.pyi:3920-3922 and return `GetIsCloned`/`GetIsOwnerXlated`/`GetIsPrimary` (VARIANT_BOOL) at PyRxCore/PyAcadObject.cpp:3394-3407 via PyRxCore/PyAcadObjectImpl.cpp:3966-3985 against `get_IsCloned`/`get_IsOwnerXlated`/`get_IsPrimary` at M:\Dev\ArxSdk\BrxSDK11\inc\COM\ax_bricscaddb.h:75216-75223; `key`/`value` at PyRxCore/PyAcadObject.cpp:3383-3384 match `-> PyDb.ObjectId` at pyrx/PyAx.pyi:3923-3924, wrap `GetKey`/`GetValue` in `PyDbObjectId` at PyRxCore/PyAcadObject.cpp:3409-3417 via `get_key`/`get_Value` at PyRxCore/PyAcadObjectImpl.cpp:3987-4001 against M:\Dev\ArxSdk\BrxSDK11\inc\COM\ax_bricscaddb.h:75225-75229 (no key/value swap); static `className` at PyRxCore/PyAcadObject.cpp:3385 matches `@staticmethod` at pyrx/PyAx.pyi:3918-3919 and returns `"AcadIdPair"` at PyRxCore/PyAcadObject.cpp:3419-3422. `__reduce__` at pyrx/PyAx.pyi:3917 is a generated stub entry, not a separate `.def`.
  Proposed fix: Add a CAD test exercising `isCloned()`, `isOwnerXlated()`, `isPrimary()`, `key()`, `value()`, and static `className()`.

---
module: PyBrx
class: Core
verdict: FINDINGS
pyi: pyrx/PyBrx.pyi:195
binding: PyRxCore/PyBrxCore.cpp:18
---
## Findings
- [BLOCKER] OVERLOAD — PyRxCore/PyBrxCore.cpp:21 (binding side) vs PyRxCore/PyBrxCore.h:18 (C++/SDK side)
  Evidence: pyi declares a single `getConstraintsGroup(blockRefId, createIfNotExist: bool = False)` at pyrx/PyBrx.pyi:221-223, but the 1-argument overload at PyRxCore/PyBrxCore.cpp:21 (`.def("getConstraintsGroup", &PyBrxCore::getConstraintsGroup1)`) has no `.staticmethod` and no `DS.SARGS`, while the 2-argument overload at PyRxCore/PyBrxCore.cpp:22 is static but requires both arguments (PyRxCore/PyBrxCore.h:19). `DS.SARGS` only returns a doc string (PyRxCore/PyDocString.h:15-16) and no `arg()` default is given, so the `= False` in the doc string at PyRxCore/PyBrxCore.cpp:22 is not a runtime default. The class is `no_init` (PyRxCore/PyBrxCore.cpp:18), so no instance can be created to call the non-static 1-argument overload, and a 1-argument call from Python fails overload resolution despite the SDK default `bool createIfNotExist = false` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\AcConstraints3d.h:576-577. The C++ delegation itself is correct: `getConstraintsGroup1` forwards `false` at PyRxCore/PyBrxCore.cpp:56-59.
  Proposed fix: Add `.staticmethod("getConstraintsGroup")` (and a `DS.SARGS` doc string) to the `getConstraintsGroup1` binding at PyRxCore/PyBrxCore.cpp:21, or bind `getConstraintsGroup2` once with `arg("createIfNotExist") = false`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxCore.cpp:20 (binding side) vs PyRxCore/PyBrxCore.cpp:52 (C++/SDK side)
  Evidence: pyi declares `getOpenObjects() -> list[PyDb.ObjectId]` at pyrx/PyBrx.pyi:227, hand-entered in pyrx/doc_utils/resources/return_types.json:2726-2728, but the wrapper at PyRxCore/PyBrxCore.cpp:45-53 fills the list with `PyDbObject(item, false)` for each `AcDbObject*` from `BRX::getOpenObjects(AcArray<AcDbObject*>&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\brxDevHelper.h:14. `PyDbObject` is bound as `DbObject` at PyRxCore/PyDbObject.cpp:277, so the runtime return is `list[PyDb.DbObject]`, not `list[PyDb.ObjectId]`.
  Proposed fix: Change the `return_types.json` entry for `PyBrx::Core::getOpenObjects` to `list[PyDb.DbObject]` and regenerate pyrx/PyBrx.pyi; alternatively, if `ObjectId`s are intended, convert each item via `PyDbObject(item, false).objectId()` in the wrapper.
- [INFO] TEST_GAP — PyRxCore/PyBrxCore.cpp:18 (binding side) vs AI/Data/classes_without_tests.json:546 (C++/SDK side)
  Evidence: `PyBrx.Core` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:546-549 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `Core` static methods, at minimum `getOpenObjects()`, the 1- and 2-argument `getConstraintsGroup()` forms, and `isLicenseAvailable()`.

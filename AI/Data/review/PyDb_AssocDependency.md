---
module: PyDb
class: AssocDependency
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:3198
binding: PyRxCore/PyDbAssocAction.cpp:191
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbAssocAction.cpp:237 vs PyRxCore/PyDbAssocAction.cpp:506-509
  Evidence: `.def("desc", &PyDbAssocDependency::desc, ...)` at PyRxCore/PyDbAssocAction.cpp:237 and the `.pyi` at pyrx/PyDb.pyi:3223-3232 present `desc()` as this class's descriptor, but C++ does `return PyRxClass(AcDbAssocAction::desc(), false);` at PyRxCore/PyDbAssocAction.cpp:508. The SDK declares `ACDB_DECLARE_MEMBERS(AcDbAssocDependency)` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocDependency.h:72, so `AcDbAssocDependency::desc()` exists; the same `AcDbAssocAction::desc()` return is correct only in `PyDbAssocAction::desc()` at PyRxCore/PyDbAssocAction.cpp:1220-1221.
  Proposed fix: Change PyRxCore/PyDbAssocAction.cpp:508 to `return PyRxClass(AcDbAssocDependency::desc(), false);`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbAssocAction.cpp:236 vs PyRxCore/PyDbAssocAction.cpp:511-514
  Evidence: `.def("className", &PyDbAssocDependency::className, ...)` at PyRxCore/PyDbAssocAction.cpp:236 binds `AssocDependency`, but C++ does `return "AcDbAssocAction";` at PyRxCore/PyDbAssocAction.cpp:513. The SDK class is `AcDbAssocDependency` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocDependency.h:69, and the identical return is correct only in `PyDbAssocAction::className()` at PyRxCore/PyDbAssocAction.cpp:1225-1226.
  Proposed fix: Change PyRxCore/PyDbAssocAction.cpp:513 to `return "AcDbAssocDependency";`.
- [WARNING] MISSING_BINDING — PyRxCore/PyDbAssocAction.cpp:191-240 vs PyRxCore/PyDbAssocAction.h:108
  Evidence: The `class_<PyDbAssocDependency>` chain at PyRxCore/PyDbAssocAction.cpp:191-240 has no `.def("dependentOnObject", ...)` and the `.pyi` slice pyrx/PyDb.pyi:3198-3273 has no `dependentOnObject`, but the wrapper declares `PyDbObjectId dependentOnObject() const;` at PyRxCore/PyDbAssocAction.h:108, implements it at PyRxCore/PyDbAssocAction.cpp:350-353, and the SDK declares `AcDbObjectId dependentOnObject() const;` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocDependency.h:283.
  Proposed fix: Add `.def("dependentOnObject", &PyDbAssocDependency::dependentOnObject, DS.ARGS())` to the chain and regenerate pyrx/PyDb.pyi.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbAssocAction.cpp:233-235 vs PyRxCore/PyDbAssocAction.h:137-139
  Evidence: The `DS.SARGS` doc strings for `getFirstDependencyOnObject`, `getDependenciesOnObject`, and `notifyDependenciesOnObject` at PyRxCore/PyDbAssocAction.cpp:233-235 name the parameter `pObject: PyRx.DbObject`, repeated in the `.pyi` at pyrx/PyDb.pyi:3237, pyrx/PyDb.pyi:3240, and pyrx/PyDb.pyi:3257, but the wrapper takes `const PyDbObject& pObject` at PyRxCore/PyDbAssocAction.h:137-139. `DbObject` is a `PyDb` class at pyrx/PyDb.pyi:10186; there is no `PyRx.DbObject`.
  Proposed fix: Change all three `DS.SARGS` strings to `"pObject: PyDb.DbObject"` and regenerate pyrx/PyDb.pyi.
- [WARNING] DEFAULT — PyRxCore/PyDbAssocAction.cpp:201,228 vs M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocDependency.h:144-145,714
  Evidence: `.def("setStatus", ...)` at PyRxCore/PyDbAssocAction.cpp:201 and `.def("erased", ...)` at PyRxCore/PyDbAssocAction.cpp:228 require both arguments, as do the `.pyi` signatures at pyrx/PyDb.pyi:3271 and pyrx/PyDb.pyi:3233 and the wrapper declarations at PyRxCore/PyDbAssocAction.h:97,131, but the SDK declares `setStatus(AcDbAssocStatus newStatus, bool notifyOwningAction = true)` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocDependency.h:144-145 and `erased(const AcDbObject* dbObj, Adesk::Boolean isErasing = true)` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocDependency.h:714.
  Proposed fix: Bind one-argument overloads (or argument defaults) `setStatus(newStatus)` with `notifyOwningAction = true` and `erased(dbObj)` with `isErasing = true`, and regenerate pyrx/PyDb.pyi.
- [INFO] TEST_GAP — PyRxCore/PyDbAssocAction.cpp:191 vs AI/Data/classes_without_tests.json:1146-1149
  Evidence: `PyDb.AssocDependency` is listed in AI/Data/classes_without_tests.json:1146-1149 (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test covering `desc()`/`className()`, `dependentOnObject()`, `setStatus`/`erased` defaults, and the static `*OnObject` helpers.

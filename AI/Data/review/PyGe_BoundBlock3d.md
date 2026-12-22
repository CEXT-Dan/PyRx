---
module: PyGe
class: BoundBlock3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:297
binding: PyRxCore/PyGeBoundBlock3d.cpp:19
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyGeBoundBlock3d.cpp:20-21 vs PyRxCore/PyGeBoundBlock3d.cpp:47-51
  Evidence: pyi says `__init__(self, pt1: PyGe.Point3d, pt2: PyGe.Point3d, /)` at pyrx/PyGe.pyi:304-305 and the `DS.CTOR` doc string lists it at PyRxCore/PyGeBoundBlock3d.cpp:11, while the wrapper constructor `PyGeBoundBlock3d(const AcGePoint3d&, const AcGePoint3d&)` exists at PyRxCore/PyGeBoundBlock3d.cpp:47-51 (declared at PyRxCore/PyGeBoundBlock3d.h:12) and calls the SDK `set(const AcGePoint3d&, const AcGePoint3d&)` at M:\Dev\ArxSdk\ARX2027\inc\geblok3d.h:47-48. The `class_<...>` chain binds only `init<>()` and `init<const AcGePoint3d&, const AcGeVector3d&, const AcGeVector3d&, const AcGeVector3d&>`, so the two-point overload is unreachable from Python.
  Proposed fix: Add `.def(init<const AcGePoint3d&, const AcGePoint3d&>())` between PyRxCore/PyGeBoundBlock3d.cpp:20 and :21, keeping the four-argument init; the `.pyi` already matches the intended overload set.
- [WARNING] MISSING_BINDING — PyRxCore/PyGeBoundBlock3d.cpp:25-27 vs PyRxCore/PyGeBoundBlock3d.h:21
  Evidence: The chain binds `getDirection1` at PyRxCore/PyGeBoundBlock3d.cpp:25 and then binds `getDirection3` twice at PyRxCore/PyGeBoundBlock3d.cpp:26-27, with no `getDirection2` binding. The wrapper declares `getDirection2()` at PyRxCore/PyGeBoundBlock3d.h:21 and implements it at PyRxCore/PyGeBoundBlock3d.cpp:98-104, returning `dir2` from the SDK `get(AcGePoint3d&, AcGeVector3d&, AcGeVector3d&, AcGeVector3d&)` at M:\Dev\ArxSdk\ARX2027\inc\geblok3d.h:41-44. The `.pyi` likewise omits `getDirection2` (pyrx/PyGe.pyi:334-335), consistent with the generated-from-binary `.pyi` matching the defective `.def` chain rather than the C++ wrapper.
  Proposed fix: Change the duplicate at PyRxCore/PyGeBoundBlock3d.cpp:27 to `.def("getDirection2", &PyGeBoundBlock3d::getDirection2, DS.ARGS())` and regenerate the `.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyGeBoundBlock3d.cpp:19 vs AI/Data/classes_without_tests.json:1911-1912
  Evidence: `BoundBlock3d` is listed in `AI/Data/classes_without_tests.json` at lines 1911-1912, so no CAD test covers this binding chain (context only; not a defect by itself).
  Proposed fix: Add a CAD test covering the two-point constructor and `getDirection1`/`getDirection2`/`getDirection3`.

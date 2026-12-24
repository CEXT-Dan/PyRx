---
module: PyDb
class: Profile3d
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:24699
binding: PyRxCore/PyDb3dProfile.cpp:18
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:24740 (pyi side) vs PyRxCore/PyDb3dProfile.cpp:22 (binding side) and PyRxCore/PyDb3dProfile.cpp:57-60 (C++ side)
  Evidence: pyi says `def isPlanar(self, /) -> tuple[bool, PyGe.Plane]`, but the `.def("isPlanar", &PyDb3dProfile::isPlanar, DS.ARGS())` binds `bool PyDb3dProfile::isPlanar() const` at PyRxCore/PyDb3dProfile.h:25, whose body at PyRxCore/PyDb3dProfile.cpp:57-60 returns `impObj()->isPlanar()`. The SDK declaration `ACDB_PORT bool isPlanar() const;` at M:\Dev\ArxSdk\ARX2027\inc\db3dProfile.h:232 (same at ARX2026) takes no output parameter and returns only `bool`, so no `Plane` value is produced.
  Proposed fix: Change the pyi stub at pyrx/PyDb.pyi:24740 to `def isPlanar(self, /) -> bool: ...`; do not change the C++ wrapper, which correctly forwards the SDK `bool` result.
- [WARNING] MISSING_BINDING — PyRxCore/PyDb3dProfile.cpp:18-29 (binding side) vs PyRxCore/PyDb3dProfile.h:23 (C++ side) and PyRxCore/PyDb3dProfile.cpp:47-50 (wrapper body)
  Evidence: `PyDbEntity PyDb3dProfile::entity() const` is declared at PyRxCore/PyDb3dProfile.h:23 and implemented at PyRxCore/PyDb3dProfile.cpp:47-50 as `return PyDbEntity(impObj()->entity(), true);`, forwarding the SDK `ACDB_PORT AcDbEntity* entity() const;` at M:\Dev\ArxSdk\ARX2027\inc\db3dProfile.h:114, but the `class_<PyDb3dProfile, bases<PyRxObject>>` chain at PyRxCore/PyDb3dProfile.cpp:18-29 has no `.def("entity", ...)` and the pyi slice pyrx/PyDb.pyi:24699-24742 has no `entity()` method, so the wrapper is unreachable from Python.
  Proposed fix: Add `.def("entity", &PyDb3dProfile::entity, DS.ARGS())` to the chain at PyRxCore/PyDb3dProfile.cpp:18-29 and add `def entity(self, /) -> PyDb.Entity: ...` to pyrx/PyDb.pyi.
- [INFO] TEST_GAP — PyRxCore/PyDb3dProfile.cpp:18 (binding side) vs AI/Data/classes_without_tests.json:1594-1597 (test inventory side)
  Evidence: `Profile3d` is listed in `AI/Data/classes_without_tests.json:1594-1597` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the two findings above, the reviewed layers agree: `init<>` and `init<const PyDbEntity&>` at PyRxCore/PyDb3dProfile.cpp:19-20 match the `()` and `(val: PyDb.Entity)` overloads at pyrx/PyDb.pyi:24701 and pyrx/PyDb.pyi:24709 (the trailing `*args` overload at pyrx/PyDb.pyi:24717 and `__reduce__` at pyrx/PyDb.pyi:24724 are generated stub entries), the `isClosed`/`isSubent`/`isFace`/`isEdge`/`isValid` bindings at PyRxCore/PyDb3dProfile.cpp:21-26 forward to the same-named `bool` SDK members at M:\Dev\ArxSdk\ARX2027\inc\db3dProfile.h:224,240,248,256,265, and static `desc`/`className` at PyRxCore/PyDb3dProfile.cpp:27-28 return `AcDb3dProfile::desc()` and `"AcDb3dProfile"` at PyRxCore/PyDb3dProfile.cpp:82-95. No argument swaps, wrong receivers, or copy-paste body errors were found in the bound wrapper bodies.
  Proposed fix: Add a CAD test exercising construction from no argument and from an `Entity`, the five boolean predicates, `isPlanar`, `desc`, and `className` (and `entity` once bound).

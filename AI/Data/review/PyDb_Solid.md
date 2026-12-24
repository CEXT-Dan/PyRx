---
module: PyDb
class: Solid
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:26678
binding: PyRxCore/PyDbEnts.cpp:4174
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbEnts.cpp:4174 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1158 (C++/SDK side)
  Evidence: The `class_<PyDbSolid>` chain at PyRxCore/PyDbEnts.cpp:4174-4191 has no `.def("elevation", ...)` and pyrx/PyDb.pyi:26678-26791 has no `elevation` method; `PyDbSolid` declares no `elevation()` at PyRxCore/PyDbEnts.h:778-802. The SDK declares `double elevation() const;` at M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1158.
  Proposed fix: Add `double elevation() const;` to PyDbSolid (PyRxCore/PyDbEnts.h) forwarding to `impObj()->elevation()`, bind it in the chain at PyRxCore/PyDbEnts.cpp:4174 with `DS.ARGS(...)`, and add `def elevation(self, /) -> float: ...` to pyrx/PyDb.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyDbEnts.cpp:4174 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1159 (C++/SDK side)
  Evidence: The `class_<PyDbSolid>` chain at PyRxCore/PyDbEnts.cpp:4174-4191 has no `.def("setElevation", ...)` and pyrx/PyDb.pyi:26678-26791 has no `setElevation` method; `PyDbSolid` declares no `setElevation` at PyRxCore/PyDbEnts.h:778-802. The SDK declares `void setElevation(double);` at M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1159 (void return, so no `PyThrowBadEs` status check applies).
  Proposed fix: Add `void setElevation(double) const;` to PyDbSolid (PyRxCore/PyDbEnts.h) forwarding to `impObj()->setElevation(val)`, bind it in the chain at PyRxCore/PyDbEnts.cpp:4174 with `DS.ARGS({ "elevation: float" })`, and add `def setElevation(self, elevation: float, /) -> None: ...` to pyrx/PyDb.pyi.
- [INFO] TEST_GAP — PyRxCore/PyDbEnts.cpp:4174 (binding side) vs AI/Data/classes_without_tests.json:1690-1693 (test inventory side)
  Evidence: `PyDb.Solid` is listed in `AI/Data/classes_without_tests.json:1690-1693` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the missing `elevation`/`setElevation` bindings above, the reviewed layers agree: the six `init` overloads at PyRxCore/PyDbEnts.cpp:4175-4180 match the `@overload` set at pyrx/PyDb.pyi:26679-26729 and the constructors at PyRxCore/PyDbEnts.h:781-787 / PyRxCore/PyDbEnts.cpp:4194-4222; `getPointAt`/`setPointAt`/`thickness`/`setThickness`/`normal`/`setNormal` at PyRxCore/PyDbEnts.cpp:4181-4186 match pyrx/PyDb.pyi:26747-26791, the declarations at PyRxCore/PyDbEnts.h:789-794, and the SDK `AcDbSolid` methods at M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1149-1156, with the wrappers at PyRxCore/PyDbEnts.cpp:4229-4259 forwarding in the correct order; static `className`/`desc`/`cloneFrom`/`cast` at PyRxCore/PyDbEnts.cpp:4187-4190 match pyrx/PyDb.pyi:26731-26746 and return `"AcDbSolid"` / `AcDbSolid::desc()` / `PyDbObjectCloneFrom` / `PyDbObjectCast` at PyRxCore/PyDbEnts.cpp:4261-4279.
  Proposed fix: Add a CAD test exercising the constructors, `getPointAt`/`setPointAt`, `thickness`/`setThickness`, `normal`/`setNormal`, and static `cast`/`cloneFrom`/`className`/`desc` (plus `elevation`/`setElevation` once bound).

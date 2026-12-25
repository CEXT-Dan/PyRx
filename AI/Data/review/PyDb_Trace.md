---
module: PyDb
class: Trace
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:32810
binding: PyRxCore/PyDbEnts.cpp:4301
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbEnts.cpp:4301 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1189 (C++/SDK side)
  Evidence: The `class_<PyDbTrace>` chain at PyRxCore/PyDbEnts.cpp:4301-4317 has no `.def("elevation", ...)` and pyrx/PyDb.pyi:32810-32899 has no `elevation` method; `PyDbTrace` declares no `elevation()` at PyRxCore/PyDbEnts.h:808-831. The SDK declares `double elevation() const;` at M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1189.
  Proposed fix: Add `double elevation() const;` to PyDbTrace (PyRxCore/PyDbEnts.h) forwarding to `impObj()->elevation()`, bind it in the chain at PyRxCore/PyDbEnts.cpp:4301 with `DS.ARGS(...)`, and add `def elevation(self, /) -> float: ...` to pyrx/PyDb.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyDbEnts.cpp:4301 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1190 (C++/SDK side)
  Evidence: The `class_<PyDbTrace>` chain at PyRxCore/PyDbEnts.cpp:4301-4317 has no `.def("setElevation", ...)` and pyrx/PyDb.pyi:32810-32899 has no `setElevation` method; `PyDbTrace` declares no `setElevation()` at PyRxCore/PyDbEnts.h:808-831. The SDK declares `void setElevation(double);` at M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1190 (void return, so no `PyThrowBadEs` status check applies).
  Proposed fix: Add `void setElevation(double) const;` to PyDbTrace (PyRxCore/PyDbEnts.h) forwarding to `impObj()->setElevation(val)`, bind it in the chain at PyRxCore/PyDbEnts.cpp:4301 with `DS.ARGS({ "elevation: float" })`, and add `def setElevation(self, elevation: float, /) -> None: ...` to pyrx/PyDb.pyi.
- [INFO] TEST_GAP — PyRxCore/PyDbEnts.cpp:4301 (binding side) vs AI/Data/classes_without_tests.json:1750-1753 (test inventory side)
  Evidence: `PyDb.Trace` is listed in `AI/Data/classes_without_tests.json:1750-1753` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the missing `elevation`/`setElevation` bindings above, the reviewed layers agree: the five `init` overloads at PyRxCore/PyDbEnts.cpp:4302-4306 match the `@overload` set at pyrx/PyDb.pyi:32811-32842 and the constructors at PyRxCore/PyDbEnts.h:811-815 / PyRxCore/PyDbEnts.cpp:4320-4343; `getPointAt`/`setPointAt`/`thickness`/`setThickness`/`normal`/`setNormal` at PyRxCore/PyDbEnts.cpp:4307-4312 match pyrx/PyDb.pyi:32860-32899, the declarations at PyRxCore/PyDbEnts.h:818-823, and the SDK `AcDbTrace` methods at M:\Dev\ArxSdk\ARX2027\inc\dbents.h:1180-1187, with the wrappers at PyRxCore/PyDbEnts.cpp:4350-4380 forwarding in the correct order; static `className`/`desc`/`cloneFrom`/`cast` at PyRxCore/PyDbEnts.cpp:4313-4316 match pyrx/PyDb.pyi:32844-32859 and return `"AcDbTrace"` / `AcDbTrace::desc()` / `PyDbObjectCloneFrom` / `PyDbObjectCast` at PyRxCore/PyDbEnts.cpp:4382-4400.
  Proposed fix: Add a CAD test exercising the constructors, `getPointAt`/`setPointAt`, `thickness`/`setThickness`, `normal`/`setNormal`, and static `cast`/`cloneFrom`/`className`/`desc` (plus `elevation`/`setElevation` once bound).

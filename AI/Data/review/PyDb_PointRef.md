---
module: PyDb
class: PointRef
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:23375
binding: PyRxCore/PyDbPointRef.cpp:10
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbPointRef.cpp:10 (binding side) vs AI/Data/classes_without_tests.json:1578-1581 (C++/SDK side)
  Evidence: `PyDb.PointRef` is listed in AI/Data/classes_without_tests.json:1578-1581 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding, wrapper bodies, and SDK declarations otherwise agree: `no_init` at PyRxCore/PyDbPointRef.cpp:10 matches the raising `__init__` at pyrx/PyDb.pyi:23376-23380 and the pointer-only constructors at PyRxCore/PyDbPointRef.h:15-16 (bodies at PyRxCore/PyDbPointRef.cpp:16-24 delegate to `PyRxObject(ptr, autoDelete, false)`); static `desc`/`className` at PyRxCore/PyDbPointRef.cpp:11-12 match the `@staticmethod`s at pyrx/PyDb.pyi:23382-23392, the declarations at PyRxCore/PyDbPointRef.h:18-19, and the bodies at PyRxCore/PyDbPointRef.cpp:26-34 (`desc()` wraps `AcDbPointRef::desc()`; `className()` returns `"AcDbPointRef"`), both parameterless so `DS.SARGS(15560)`/`DS.SARGS()` have no argument names to drift. The SDK declares `class AcDbPointRef : public AcRxObject` with `ACRX_DECLARE_MEMBERS(AcDbPointRef)` at M:\Dev\ArxSdk\ARX2026\inc\dbdimptref.h:26-29, whose expansion provides `static AcRxClass* desc()` and `static className()` returning `"AcDbPointRef"` at M:\Dev\ArxSdk\ARX2026\inc\rxboiler.h:89-95; `impObj()` at PyRxCore/PyDbPointRef.cpp:36-42 null-guards and `static_cast`s to `AcDbPointRef*`. `__reduce__` at pyrx/PyDb.pyi:23381 is generated stub boilerplate, not a separate `.def`.
  Proposed fix: Add a CAD test asserting `PyDb.PointRef()` raises (matching `no_init`), `PyDb.PointRef.className() == "AcDbPointRef"`, and `PyDb.PointRef.desc()` resolves to the `AcDbPointRef` descriptor, exercised through a concrete subclass such as `OsnapPointRef`.

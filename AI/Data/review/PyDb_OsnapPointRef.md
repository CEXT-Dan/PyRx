---
module: PyDb
class: OsnapPointRef
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:22261
binding: PyRxCore/PyDbPointRef.cpp:53
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbPointRef.cpp:59 (binding side) vs PyRxCore/PyDbPointRef.cpp:115-116 (C++/SDK side)
  Evidence: `.def("setIntIdPath", ...)` at PyRxCore/PyDbPointRef.cpp:59 and `pyrx/PyDb.pyi:22310` advertise `setIntIdPath(id, sub, gsMarker)` unconditionally, but `PyDbOsnapPointRef::setIntIdPath` throws `PyNotimplementedByHost{}` unconditionally under `#if defined(_BRXTARGET270)` at PyRxCore/PyDbPointRef.cpp:115-116. `_BRXTARGET270` is defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95, although the SDK declares `Acad::ErrorStatus setIntIdPath(const AcDbFullSubentPath&)` at M:\Dev\ArxSdk\ARX2022\inc\dbdimptref.h:148 and at M:\Dev\ArxSdk\BRXSDK_PYRX_V25_2_02\inc\AcDb\AcDbOsnapPointRef.h:39 (also BRXSDK16 at AcDbOsnapPointRef.h:27, V26_1_05 at :39, and V27_1_05 at :39). The `#else` branch at PyRxCore/PyDbPointRef.cpp:118-119 forwards correctly via `PyThrowBadEs(impObj()->setIntIdPath(idPath))`.
  Proposed fix: Remove the `_BRXTARGET270` guard at PyRxCore/PyDbPointRef.cpp:115-116 and always build the `AcDbFullSubentPath` and call `PyThrowBadEs(impObj()->setIntIdPath(idPath))`, as in the `#else` branch.
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbPointRef.cpp:55 (binding side) vs PyRxCore/PyDbPointRef.cpp:74-79 (C++/SDK side)
  Evidence: `init<const AcGePoint3d&>` at PyRxCore/PyDbPointRef.cpp:55 binds `PyDbOsnapPointRef(const AcGePoint3d&)` (PyRxCore/PyDbPointRef.h:33), whose `#if defined(_BRXTARGET270)` branch at PyRxCore/PyDbPointRef.cpp:75-79 default-constructs `AcDbOsnapPointRef()` and calls `impObj()->setPoint(refPt)`, discarding the returned `Acad::ErrorStatus` (SDK `setPoint` at M:\Dev\ArxSdk\BRXSDK_PYRX_V25_2_02\inc\AcDb\AcDbOsnapPointRef.h:49, also M:\Dev\ArxSdk\ARX2022\inc\dbdimptref.h:153). The `#else` branch at PyRxCore/PyDbPointRef.cpp:81-84 instead uses `new AcDbOsnapPointRef(refPt)`, and the `AcDbOsnapPointRef(const AcGePoint3d&)` constructor exists in the SDK at M:\Dev\ArxSdk\ARX2022\inc\dbdimptref.h:129 and M:\Dev\ArxSdk\BRXSDK_PYRX_V25_2_02\inc\AcDb\AcDbOsnapPointRef.h:14 (also BRXSDK16 at :11, V26_1_05 at :14, and V27_1_05 at :14).
  Proposed fix: Use `new AcDbOsnapPointRef(refPt)` unconditionally at PyRxCore/PyDbPointRef.cpp:75-84; if the workaround must stay, propagate the status with `PyThrowBadEs(impObj()->setPoint(refPt))`.
- [INFO] TEST_GAP — PyRxCore/PyDbPointRef.cpp:53 (binding side) vs AI/Data/classes_without_tests.json:1522-1525 (C++/SDK side)
  Evidence: `PyDb.OsnapPointRef` is listed in AI/Data/classes_without_tests.json:1522-1525 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound `OsnapPointRef` constructors and methods, including `setIntIdPath` on a BRX build.

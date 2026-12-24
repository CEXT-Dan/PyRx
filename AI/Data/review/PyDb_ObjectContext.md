---
module: PyDb
class: ObjectContext
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:21700
binding: PyRxCore/PyDbObjectContext.cpp:200
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbObjectContext.cpp:200 (binding side) vs AI/Data/classes_without_tests.json:1490-1493 (test inventory side)
  Evidence: `PyDb.ObjectContext` is listed in `AI/Data/classes_without_tests.json:1490-1493` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyDbObjectContext.cpp:200 matches the non-instantiable `__init__` at pyrx/PyDb.pyi:21701-21705; `getName`/`setName`/`uniqueIdentifier`/`collectionName`/`desc`/`className` at PyRxCore/PyDbObjectContext.cpp:201-206 match pyrx/PyDb.pyi:21708-21722, the declarations at PyRxCore/PyDbObjectContext.h:71-76, and the wrapper bodies at PyRxCore/PyDbObjectContext.cpp:220-250 forwarding to the SDK `AcDbObjectContext` methods at M:\Dev\ArxSdk\ARX2027\inc\dbObjContext.h:68, 87, 107, 125 (with `PyThrowBadEs` for the `Acad::ErrorStatus` methods and `utf8_to_wstr`/`wstr_to_utf8` string conversions), `desc()` delegating to `AcDbObjectContext::desc()` at PyRxCore/PyDbObjectContext.cpp:242-245, and `className()` returning `"AcDbObjectContext"` at PyRxCore/PyDbObjectContext.cpp:247-250.
  Proposed fix: Add a CAD test exercising `getName`/`setName`, `uniqueIdentifier`, `collectionName`, and the static `desc`/`className` on a concrete derived context (e.g. via `ObjectContextCollection`/`AnnotationScale`).

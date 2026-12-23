---
module: PyDb
class: AnnotationScale
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:2638
binding: PyRxCore/PyDbObjectContext.cpp:265
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbObjectContext.cpp:265 vs AI/Data/classes_without_tests.json:1138
  Evidence: `PyDb.AnnotationScale` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1138-1141 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyDbAnnotationScale>` chain at PyRxCore/PyDbObjectContext.cpp:265-278 (`init<>()`, `copyFrom`, `getPaperUnits`, `getDrawingUnits`, `getScale`, `getIsTemporaryScale`, `setPaperUnits`, `setDrawingUnits`, `matchScaleId`, static `desc`/`className`/`cast`) matches the `.pyi` slice at pyrx/PyDb.pyi:2638-2662 and the declarations at PyRxCore/PyDbObjectContext.h:85-102; wrapper bodies at PyRxCore/PyDbObjectContext.cpp:296-360 use the correct receiver and out-parameters for SDK `AcDbAnnotationScale` at M:\Dev\ArxSdk\ARX2027\inc\dbAnnotationScale.h:155, 176, 197, 218, 239, 264, 286 (and inherited `copyFrom` via `PyRxObject::copyFrom` at PyRxCore/PyRxObject.h:104, forwarding to the SDK `copyFrom` at M:\Dev\ArxSdk\ARX2027\inc\dbAnnotationScale.h:134). Inherited `getName`/`setName`/`uniqueIdentifier`/`collectionName` are bound in the base `ObjectContext` chain at PyRxCore/PyDbObjectContext.cpp:200-208.
  Proposed fix: Add a CAD test exercising `AnnotationScale()`, `getPaperUnits`/`setPaperUnits`, `getDrawingUnits`/`setDrawingUnits`, `getScale`, `getIsTemporaryScale`, `matchScaleId`, `copyFrom`, and static `desc`/`className`/`cast`.

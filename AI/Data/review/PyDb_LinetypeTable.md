---
module: PyDb
class: LinetypeTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:20125
binding: PyRxCore/PyDbSymbolTable.cpp:424
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTable.cpp:424 (binding side) vs AI/Data/classes_without_tests.json:1454-1457 (C++/SDK side)
  Evidence: `PyDb.LinetypeTable` is listed in AI/Data/classes_without_tests.json:1454-1457 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding chain, wrapper bodies, and SDK declarations otherwise agree: the three `init` overloads (PyRxCore/PyDbSymbolTable.cpp:425-427) match the constructors at PyRxCore/PyDbSymbolTable.cpp:441-454 and the `openAcDbObject` defaults (`kForRead`, `False`) at PyRxCore/PyDbObjectId.h:55, matching the single `__init__` at pyrx/PyDb.pyi:20126-20132; `add` at PyRxCore/PyDbSymbolTable.cpp:456-463 matches `AcDbLinetypeTable::add(AcDbObjectId&, AcDbLinetypeTableRecord*)` at M:\Dev\ArxSdk\ARX2027\inc\dbsymtb.h:1181-1185, using the correct `impObj()` receiver (`AcDbLinetypeTable*`, PyRxCore/PyDbSymbolTable.cpp:485-491), the `isWriteEnabled()` guard at M:\Dev\ArxSdk\ARX2027\inc\dbObject.h:315, and the `val: PyDb.LinetypeTableRecord` name in both the `DS.ARGS` at PyRxCore/PyDbSymbolTable.cpp:428 and pyrx/PyDb.pyi:20134; `desc`/`cast`/`cloneFrom`/`className` at PyRxCore/PyDbSymbolTable.cpp:465-483 use the correct `AcDbLinetypeTable` type and match the `@staticmethod` signatures at pyrx/PyDb.pyi:20142-20157, and the inherited `__reduce__` at pyrx/PyDb.pyi:20133 is not shadowed in this chain.
  Proposed fix: Add a dedicated CAD test for `LinetypeTable` covering construction by id/mode/erased, `add` (including the not-open-for-write error), and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

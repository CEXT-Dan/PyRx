---
module: PyDb
class: AbstractViewTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:1928
binding: PyRxCore/PyDbSymbolTable.cpp:734
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTable.cpp:734 (binding side) vs AI/Data/classes_without_tests.json:1126 (C++/SDK side)
  Evidence: `PyDb.AbstractViewTable` is listed in AI/Data/classes_without_tests.json:1126-1129 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding chain, wrapper bodies, and SDK declarations otherwise agree: the three `init` overloads (PyRxCore/PyDbSymbolTable.cpp:735-737) match the constructors at PyRxCore/PyDbSymbolTable.cpp:751-764 and the `openAcDbObject` defaults (`kForRead`, `False`) at PyRxCore/PyDbObjectId.h:55, `add` at PyRxCore/PyDbSymbolTable.cpp:766-771 matches the `AcDbAbstractViewTable::add` overloads at M:\Dev\ArxSdk\ARX2017\inc\dbsymtb.h:225-227, and `desc`/`cast`/`cloneFrom`/`className` at PyRxCore/PyDbSymbolTable.cpp:773-791 use the correct `AcDbAbstractViewTable` type.
  Proposed fix: Add a dedicated CAD test for `AbstractViewTable` covering construction by id/mode/erased, `add` (including the not-open-for-write error), and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

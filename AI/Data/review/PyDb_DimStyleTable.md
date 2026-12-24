---
module: PyDb
class: DimStyleTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:11717
binding: PyRxCore/PyDbSymbolTable.cpp:202
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTable.cpp:202 (binding side) vs AI/Data/classes_without_tests.json:1250-1253 (C++/SDK side)
  Evidence: `PyDb.DimStyleTable` is listed in AI/Data/classes_without_tests.json:1250-1253 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding chain, wrapper bodies, and SDK declarations otherwise agree: the three `init` overloads (PyRxCore/PyDbSymbolTable.cpp:203-205) match the constructors at PyRxCore/PyDbSymbolTable.h:55-58 / PyRxCore/PyDbSymbolTable.cpp:219-232 and the `openAcDbObject` defaults (`kForRead`, `False`) at PyRxCore/PyDbObjectId.h:55, matching the single `__init__` at pyrx/PyDb.pyi:11718-11724; `add` at PyRxCore/PyDbSymbolTable.cpp:234-241 matches `AcDbDimStyleTable::add(AcDbObjectId&, AcDbDimStyleTableRecord*)` at M:\Dev\ArxSdk\ARX2022\inc\dbsymtb.h:1381-1385, using the correct `impObj()` receiver (`AcDbDimStyleTable*`, PyRxCore/PyDbSymbolTable.cpp:263-269) and the `val: PyDb.DimStyleTableRecord` name in both the `DS.ARGS` at PyRxCore/PyDbSymbolTable.cpp:206 and pyrx/PyDb.pyi:11726; `desc`/`cast`/`cloneFrom`/`className` at PyRxCore/PyDbSymbolTable.cpp:243-261 use the correct `AcDbDimStyleTable` type and match the `@staticmethod` signatures at pyrx/PyDb.pyi:11734-11747, and the inherited `__reduce__` at pyrx/PyDb.pyi:11725 is not shadowed in this chain.
  Proposed fix: Add a dedicated CAD test for `DimStyleTable` covering construction by id/mode/erased, `add` (including the not-open-for-write error), and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

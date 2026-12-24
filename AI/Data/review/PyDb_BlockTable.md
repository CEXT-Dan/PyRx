---
module: PyDb
class: BlockTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:4400
binding: PyRxCore/PyDbSymbolTable.cpp:276
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTable.cpp:276 (binding side) vs AI/Data/classes_without_tests.json:1174 (C++/SDK side)
  Evidence: `PyDb.BlockTable` is listed in AI/Data/classes_without_tests.json:1174-1177 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding chain, wrapper bodies, and SDK declarations otherwise agree: the three `init` overloads (PyRxCore/PyDbSymbolTable.cpp:277-279) match the constructors at PyRxCore/PyDbSymbolTable.h:79-81 / PyRxCore/PyDbSymbolTable.cpp:293-306 and the `openAcDbObject` defaults (`kForRead`, `False`) at PyRxCore/PyDbObjectId.h:55, matching the single `__init__` at pyrx/PyDb.pyi:4401-4407; `add` at PyRxCore/PyDbSymbolTable.cpp:308-315 matches `AcDbBlockTable::add(AcDbObjectId&, AcDbBlockTableRecord*)` at M:\Dev\ArxSdk\ARX2027\inc\dbsymtb.h:1048-1051 and the `add` signature at pyrx/PyDb.pyi:4409; `desc`/`cast`/`cloneFrom`/`className` at PyRxCore/PyDbSymbolTable.cpp:317-335 use the correct `AcDbBlockTable` type, and inherited `SymbolTable` bindings (e.g. `__reduce__` at pyrx/PyDb.pyi:4408) are not shadowed in this chain.
  Proposed fix: Add a dedicated CAD test for `BlockTable` covering construction by id/mode/erased, `add` (including the not-open-for-write error), and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

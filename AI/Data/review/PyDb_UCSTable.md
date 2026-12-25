---
module: PyDb
class: UCSTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:32983
binding: PyRxCore/PyDbSymbolTable.cpp:572
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTable.cpp:572 (binding side) vs AI/Data/classes_without_tests.json:1767 (C++/SDK side)
  Evidence: `PyDb.UCSTable` is listed in AI/Data/classes_without_tests.json:1767-1768 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding chain, wrapper bodies, and SDK declarations otherwise agree: the three `init` overloads (PyRxCore/PyDbSymbolTable.cpp:573-575) match the constructors at PyRxCore/PyDbSymbolTable.cpp:589-601 (declared PyRxCore/PyDbSymbolTable.h:170-172) and the `openAcDbObject` defaults (`kForRead`, `False`) at PyRxCore/PyDbObjectId.h:55, covering the single defaulted `__init__` at pyrx/PyDb.pyi:32984-32990; `add` at PyRxCore/PyDbSymbolTable.cpp:576 matches `PyDbUCSTable::add(const PyDbUCSTableRecord&)` at PyRxCore/PyDbSymbolTable.h:174, whose body at PyRxCore/PyDbSymbolTable.cpp:604-611 forwards `id.m_id` and `entry.impObj()` to `AcDbUCSTable::add(AcDbObjectId&, AcDbUCSTableRecord*)` at M:\Dev\ArxSdk\ARX2028\inc\dbsymtb.h:1305-1309 with `DS.ARGS` name `val` matching pyrx/PyDb.pyi:32992; `desc`/`cast`/`cloneFrom`/`className` at PyRxCore/PyDbSymbolTable.cpp:577-580 match the `@staticmethod` signatures at pyrx/PyDb.pyi:32999-33002, and their bodies at PyRxCore/PyDbSymbolTable.cpp:613-631 use the correct `AcDbUCSTable` type (`AcDbUCSTable::desc()`, `PyDbObjectCloneFrom<PyDbUCSTable, AcDbUCSTable>`, `PyDbObjectCast<PyDbUCSTable>`, `"AcDbUCSTable"`).
  Proposed fix: Add a dedicated CAD test for `UCSTable` covering construction by id/mode/erased, `add` (including the not-open-for-write error), and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

---
module: PyDb
class: TextStyleTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:32474
binding: PyRxCore/PyDbSymbolTable.cpp:350
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTable.cpp:350 (binding side) vs AI/Data/classes_without_tests.json:1742-1745 (C++/SDK side)
  Evidence: `PyDb.TextStyleTable` is listed in AI/Data/classes_without_tests.json:1742-1745 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding chain, wrapper bodies, and SDK declarations otherwise agree: the three `init` overloads (PyRxCore/PyDbSymbolTable.cpp:351-353) match the constructors at PyRxCore/PyDbSymbolTable.h:102-104 / PyRxCore/PyDbSymbolTable.cpp:367-380 and the `openAcDbObject` defaults (`kForRead`, `False`) at PyRxCore/PyDbObjectId.h:55, matching the single `__init__` at pyrx/PyDb.pyi:32475-32481; `add` at PyRxCore/PyDbSymbolTable.cpp:382-389 forwards `(id.m_id, entry.impObj())` in SDK order for `add(AcDbObjectId&, AcDbTextStyleTableRecord*)` at M:\Dev\ArxSdk\ARX2027\inc\dbsymtb.h:1138-1142, using the correct `impObj()` receiver (`AcDbTextStyleTable*`, PyRxCore/PyDbSymbolTable.cpp:411-417) and the `isWriteEnabled()` guard, matching the `val: PyDb.TextStyleTableRecord` name in both the `DS.ARGS` at PyRxCore/PyDbSymbolTable.cpp:354 and pyrx/PyDb.pyi:32483; `desc`/`cast`/`cloneFrom`/`className` at PyRxCore/PyDbSymbolTable.cpp:355-358 and :391-409 use the correct `AcDbTextStyleTable` type and match the `@staticmethod` signatures at pyrx/PyDb.pyi:32490-32497, and the inherited `__reduce__` at pyrx/PyDb.pyi:32482 is not shadowed in this chain.
  Proposed fix: Add a dedicated CAD test for `TextStyleTable` covering construction by id/mode/erased, `add` (including the not-open-for-write error), and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

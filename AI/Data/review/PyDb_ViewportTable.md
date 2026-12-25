---
module: PyDb
class: ViewportTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:35275
binding: PyRxCore/PyDbSymbolTable.cpp:806
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyDbSymbolTable.cpp:811 (binding side) vs PyRxCore/PyDbSymbolTable.h:243 (C++/SDK side)
  Evidence: pyi says `add(self, val: PyDb.AbstractViewTableRecord, /) -> ObjectId` at pyrx/PyDb.pyi:35284 and the `.def` doc string says `DS.ARGS({ "val: PyDb.AbstractViewTableRecord" }, 10013)` at PyRxCore/PyDbSymbolTable.cpp:811, but C++ does `PyDbObjectId add(const PyDbViewportTableRecord& entry)` at PyRxCore/PyDbSymbolTable.h:243, implemented at PyRxCore/PyDbSymbolTable.cpp:844-849. Boost.Python conversion therefore accepts only `ViewportTableRecord`, not the broader `AbstractViewTableRecord` advertised in both the `.pyi` and `DS.ARGS`. The SDK declaration agrees with the C++ wrapper: `Acad::ErrorStatus add(AcDbViewportTableRecord* pRecord)` at M:\Dev\ArxSdk\ARX2027\inc\dbsymtb.h:1342-1345.
  Proposed fix: Change the parameter type to `PyDb.ViewportTableRecord` in both pyrx/PyDb.pyi:35284 and the `DS.ARGS` list at PyRxCore/PyDbSymbolTable.cpp:811 (keeping the parameter name `val` and return type `ObjectId`).
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTable.cpp:806 (binding side) vs AI/Data/classes_without_tests.json:1810-1813 (C++/SDK side)
  Evidence: `PyDb.ViewportTable` is listed in AI/Data/classes_without_tests.json:1810-1813 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the `add` finding above, the binding otherwise matches: the four `init` overloads at PyRxCore/PyDbSymbolTable.cpp:807-810 match the constructors at PyRxCore/PyDbSymbolTable.h:237-241 and PyRxCore/PyDbSymbolTable.cpp:819-837, with the 1-argument form defaulting via `openAcDbObject` to `kForRead`/`False` at PyRxCore/PyDbObjectId.h:55; `desc`/`cast`/`cloneFrom`/`className` at PyRxCore/PyDbSymbolTable.cpp:812-815 match the header at PyRxCore/PyDbSymbolTable.h:244-247 and the bodies at PyRxCore/PyDbSymbolTable.cpp:851-869 (correct `AcDbViewportTable` / `"AcDbViewportTable"`); `__reduce__` at pyrx/PyDb.pyi:35283 is a generated stub entry, not a separate `.def` in this chain.
  Proposed fix: Add a dedicated CAD test for `ViewportTable` covering construction by id/mode/erased, `add` with a `ViewportTableRecord` (including the not-open-for-write error), and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

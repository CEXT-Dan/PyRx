---
module: PyDb
class: TextStyleTableRecord
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:32507
binding: PyRxCore/PyDbSymbolTableRecord.cpp:3804
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyDbSymbolTableRecord.cpp:3822 (binding side) vs PyRxCore/PyDbSymbolTableRecord.cpp:3926-3929 (C++/SDK side)
  Evidence: `.def("setPriorSize", &PyDbTextStyleTableRecord::setPriorSize, DS.ARGS({ "val : int" }, 9709))` at PyRxCore/PyDbSymbolTableRecord.cpp:3822 and `def setPriorSize(self, val: int, /)` at pyrx/PyDb.pyi:32682 declare `val` as `int`, but the wrapper takes `double priorSize` (declared at PyRxCore/PyDbSymbolTableRecord.h:695, defined at PyRxCore/PyDbSymbolTableRecord.cpp:3926) and forwards it to the SDK `Acad::ErrorStatus setPriorSize(double priorSize)` at M:\Dev\ArxSdk\ARX2027\inc\dbsymtb.h:387. Fractional sizes are therefore accepted at runtime (via the `double` function pointer) but rejected by type checkers following the `int` stub/doc.
  Proposed fix: Change `DS.ARGS({ "val : int" }, 9709)` to `DS.ARGS({ "val : float" }, 9709)` at PyRxCore/PyDbSymbolTableRecord.cpp:3822 and `val: int` to `val: float` at pyrx/PyDb.pyi:32682.
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTableRecord.cpp:3804 (binding side) vs AI/Data/classes_without_tests.json:1746-1749 (C++/SDK side)
  Evidence: `PyDb.TextStyleTableRecord` is listed in `AI/Data/classes_without_tests.json:1746-1749` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering construction overloads, the `setPriorSize` float behaviour once fixed, and the remaining getters/setters.

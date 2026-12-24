---
module: PyDb
class: CellRange
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:4981
binding: PyRxCore/PyDbTable.cpp:604
---
## Findings
- [BLOCKER] OVERLOAD — PyRxCore/PyDbTable.cpp:615-616 (binding side) vs PyRxCore/PyDbTable.cpp:69-89 (C++/SDK side)
  Evidence: `.pyi` says `__init__(self, topRow: int = -1, leftColumn: int = -1, bottomRow: int = -1, rightColumn: int = -1, /)` at pyrx/PyDb.pyi:4983-4985, implying 0–4 arguments all work, and the `.def` at PyRxCore/PyDbTable.cpp:616 repeats those defaults in `DSCR.ARGS`. But `DS.ARGS` only returns a doc string (PyRxCore/PyDocString.h:8-9) and no `arg()` defaults are registered; the actual overloads are `AcCellRangeInit1()` with no arguments (PyRxCore/PyDbTable.cpp:69-76) and `AcCellRangeInit2(int tr, int lc, int br, int rc)` requiring all four arguments (PyRxCore/PyDbTable.cpp:78-89), so `CellRange(1)`, `CellRange(1, 2)` and `CellRange(1, 2, 3)` raise `TypeError` despite the advertised defaults. The argument/member order itself is correct: `tr, lc, br, rc` matches `mnTopRow, mnLeftColumn, mnBottomRow, mnRightColumn` at M:\Dev\ArxSdk\ARX2027\inc\AcCell.h:32-35 in both the brace-init at PyRxCore/PyDbTable.cpp:88 and the `_ZRXTARGET270` assignments at PyRxCore/PyDbTable.cpp:82-85.
  Proposed fix: Register real defaults on the four-argument constructor, e.g. `.def("__init__", make_constructor(&AcCellRangeInit2), arg("topRow") = -1, arg("leftColumn") = -1, arg("bottomRow") = -1, arg("rightColumn") = -1, ...)`, or add 1–3 argument overloads; alternatively correct the `.pyi` to two `@overload`s: `__init__()` and `__init__(topRow: int, leftColumn: int, bottomRow: int, rightColumn: int)`.
- [WARNING] PROPERTY — PyRxCore/PyDbTable.cpp:605-608 (binding side) vs pyrx/PyDb.pyi:4988-4995 (pyi side)
  Evidence: The binding uses `.def_readwrite` for `topRow`, `leftColumn`, `bottomRow` and `rightColumn` at PyRxCore/PyDbTable.cpp:605-608, so all four properties are writable at runtime (fields `int mnTopRow; int mnLeftColumn; int mnBottomRow; int mnRightColumn;` at M:\Dev\ArxSdk\ARX2027\inc\AcCell.h:32-35), but the `.pyi` declares only getter `@property` definitions at pyrx/PyDb.pyi:4988-4995 with no setters.
  Proposed fix: Add `@topRow.setter`, `@leftColumn.setter`, `@bottomRow.setter` and `@rightColumn.setter` (taking `int`) to the `.pyi`, or change the binding to `.def_property` with read-only getters if writability is not intended.
- [INFO] TEST_GAP — PyRxCore/PyDbTable.cpp:604 (binding side) vs AI/Data/classes_without_tests.json:1194-1197 (test inventory side)
  Evidence: `PyDb.CellRange` is listed in `AI/Data/classes_without_tests.json:1194-1197`. The only existing coverage, `tests/test_core/test_PyDb/test_entity.py:295-305`, exercises only `CellRange()` and `CellRange(1, 2, 3, 4)` plus the four getters; it does not cover 1–3 argument construction, property setters, `__getitem__`/`__setitem__`, `__eq__`/`__ne__`, or `__str__`/`__repr__`.
  Proposed fix: Add a dedicated test covering construction (including the 1–3 argument cases once fixed), item access, equality, string representations, and property assignment.

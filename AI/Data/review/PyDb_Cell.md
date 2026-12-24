---
module: PyDb
class: Cell
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:4905
binding: PyRxCore/PyDbTable.cpp:591
---
## Findings
- [BLOCKER] OVERLOAD — PyRxCore/PyDbTable.cpp:600-601 (binding side) vs PyRxCore/PyDbTable.cpp:9-17 (C++ side)
  Evidence: `.pyi` says `__init__(self, row: int = -1, column: int = -1)` at pyrx/PyDb.pyi:4907, implying `Cell()`, `Cell(row)`, and `Cell(row, column)` all work, and the `.def` at PyRxCore/PyDbTable.cpp:601 repeats `row : int=-1, column : int=-1` in `DSCELL.ARGS`. But `DS.ARGS` only returns a doc string (PyRxCore/PyDocString.h:8-9) and no `arg()` defaults are registered; the actual overloads are `AcCellInit1()` with no arguments (PyRxCore/PyDbTable.cpp:9-12) and `AcCellInit2(int r, int c)` requiring both arguments (PyRxCore/PyDbTable.cpp:14-17), so `Cell(5)` raises `TypeError` despite the advertised defaults.
  Proposed fix: Register real defaults on the two-argument constructor, e.g. `.def("__init__", make_constructor(&AcCellInit2), arg("row") = -1, arg("column") = -1, ...)`, or add a one-argument overload; alternatively correct the `.pyi` to two `@overload`s: `__init__()` and `__init__(row: int, column: int)`.
- [WARNING] PROPERTY — PyRxCore/PyDbTable.cpp:592-593 (binding side) vs pyrx/PyDb.pyi:4910-4913 (pyi side)
  Evidence: The binding uses `.def_readwrite("row", &AcCell::mnRow)` and `.def_readwrite("column", &AcCell::mnColumn)` at PyRxCore/PyDbTable.cpp:592-593, so both properties are writable at runtime (fields `int mnRow; int mnColumn;` at M:\Dev\ArxSdk\ARX2027\inc\AcCell.h:22-23), but the `.pyi` declares only getter `@property` definitions for `column` and `row` at pyrx/PyDb.pyi:4910-4913 with no setters.
  Proposed fix: Add `@row.setter` and `@column.setter` (taking `int`) to the `.pyi`, or change the binding to `.def_property` with read-only getters if writability is not intended.
- [INFO] TEST_GAP — PyRxCore/PyDbTable.cpp:591 (binding side) vs AI/Data/classes_without_tests.json:1190-1193 (test inventory side)
  Evidence: `PyDb.Cell` is listed in `AI/Data/classes_without_tests.json:1190-1193`. The only existing coverage, `tests/test_core/test_PyDb/test_entity.py:287-293`, exercises only `Cell()`, `Cell(1, 1)`, and the `row`/`column` getters; it does not cover `__getitem__`/`__setitem__`, `__eq__`/`__ne__`, `__str__`/`__repr__`, property setters, or the single-argument constructor.
  Proposed fix: Add a dedicated `test_Cell.py` covering construction (including the single-argument case once fixed), item access, equality, string representations, and property assignment.

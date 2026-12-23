---
module: PyAx
class: AcadMInsertBlock
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4151
binding: PyRxCore/PyAcadEntity.cpp:5439
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadEntity.cpp:5439 (binding side) vs AI/Data/classes_without_tests.json:178-181 (test inventory side)
  Evidence: `PyAx.AcadMInsertBlock` is listed in `AI/Data/classes_without_tests.json:178-181` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `class_<PyAcadMInsertBlock, bases<PyAcadBlockReference>>("AcadMInsertBlock", boost::python::no_init)` at PyRxCore/PyAcadEntity.cpp:5439 matches the raising `__init__` at pyrx/PyAx.pyi:4152-4156, the base class at pyrx/PyAx.pyi:4151, and the declaration at PyRxCore/PyAcadEntity.h:1339-1356; `setColumns`/`columns`, `setRows`/`rows`, `setColumnSpacing`/`columnSpacing`, and `setRowSpacing`/`rowSpacing` at PyRxCore/PyAcadEntity.cpp:5440-5447 match pyrx/PyAx.pyi:4162-4169 and the wrapper bodies at PyRxCore/PyAcadEntity.cpp:5458-5496, which forward to the correct `SetColumns`/`GetColumns`, `SetRows`/`GetRows`, `SetColumnSpacing`/`GetColumnSpacing`, and `SetRowSpacing`/`GetRowSpacing` impls at PyRxCore/PyAcadEntityImpl.cpp:4773-4819 against `put_Columns`/`get_Columns`, `put_ColumnSpacing`/`get_ColumnSpacing`, `put_Rows`/`get_Rows`, and `put_RowSpacing`/`get_RowSpacing` (`long` for counts, `double` for spacings, no swaps) at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:49750-49772; static `cast`/`className` at PyRxCore/PyAcadEntity.cpp:5448-5449 match `@staticmethod` at pyrx/PyAx.pyi:4158-4161 and return `"AcadMInsertBlock"` at PyRxCore/PyAcadEntity.cpp:5503-5506. `__reduce__` at pyrx/PyAx.pyi:4157 is a generated stub entry, not a separate `.def`.
  Proposed fix: Add a CAD test exercising `columns`/`setColumns`, `rows`/`setRows`, `columnSpacing`/`setColumnSpacing`, `rowSpacing`/`setRowSpacing`, and static `cast`/`className`.

---
module: PyAx
class: AcadTable
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5805
binding: PyRxCore/PyAcadTable.cpp:51
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadTable.cpp:677 (fieldId1) and PyRxCore/PyAcadTable.cpp:682 (setFieldId1) vs PyRxCore/PyAcadTableImpl.h:95-96 and M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:53532-53540
  Evidence: pyi says fieldId(row, col) / setFieldId(row, col, id) (pyrx/PyAx.pyi:5879, 6028) and the .def targets fieldId1/setFieldId1 (PyRxCore/PyAcadTable.cpp:138-140), but C++ does `impObj()->GetFieldId(col, row)` and `impObj()->SetFieldId(col, row, id.m_id)` — row/col swapped. Impl and SDK declare `(int row, int col, ...)`.
  Proposed fix: swap to `GetFieldId(row, col, ...)` and `SetFieldId(row, col, id.m_id)` in both wrapper bodies.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadTableImpl.cpp:680 (SetCellFormat) vs PyRxCore/PyAcadTableImpl.h:113 and M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:53642-53645
  Evidence: .def("setCellFormat", ...) (PyRxCore/PyAcadTable.cpp:158) forwards correctly as `SetCellFormat(row, col, ...)` (PyRxCore/PyAcadTable.cpp:767-769), but the Impl body does `impObj()->SetCellFormat(row, row, bstrval)` — the column argument is replaced by a second `row`. Impl and SDK declare `(int row, int col, BSTR pFormat)`.
  Proposed fix: change the second argument to `col`: `impObj()->SetCellFormat(row, col, bstrval)`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadTable.cpp:69 (setInsertionPoint DS.ARGS) vs PyRxCore/PyAcadTable.h:34
  Evidence: .def says `val:float` and pyi says `setInsertionPoint(self, val: float)` (pyrx/PyAx.pyi:6058), but C++ declares `setInsertionPoint(const AcGePoint3d val)` and the wrapper forwards an AcGePoint3d (PyRxCore/PyAcadTable.cpp:334-337; PyRxCore/PyAcadTableImpl.cpp:117-121 converts it via AcGePoint3dToVariant for SDK `put_InsertionPoint(VARIANT)` at M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:53149-53150). A float argument cannot be converted to AcGePoint3d at runtime.
  Proposed fix: change DS.ARGS to `{"val:PyGe.Point3d"}` (regenerate pyi from it).
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadTable.cpp:70 (columnWidth) and PyRxCore/PyAcadTable.cpp:73 (rowHeight) vs PyRxCore/PyAcadTable.h:35 and PyRxCore/PyAcadTable.h:38
  Evidence: both .def calls use `DS.ARGS()` (no arguments) and pyi says `columnWidth(self, /)` (pyrx/PyAx.pyi:5863) and `rowHeight(self, /)` (pyrx/PyAx.pyi:5925), but C++ declares `columnWidth(int col)` / `rowHeight(int row)` and the wrappers require the index (PyRxCore/PyAcadTable.cpp:339-342, 354-357). SDK confirms `GetColumnWidth(int col)` and `GetRowHeight(int row)` (M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:53152-53154, 53163-53165).
  Proposed fix: use `DS.ARGS({ "col:int" })` for columnWidth and `DS.ARGS({ "row:int" })` for rowHeight (regenerate pyi from them).
- [BLOCKER] MISSING_BINDING — PyRxCore/PyAcadTable.cpp:89 vs PyRxCore/PyAcadTable.h:54
  Evidence: the .def at line 89 is named `clearTableStyleOverrides` and targets `&PyAcadTable::clearTableStyleOverrides` (whose C++ signature is `clearTableStyleOverrides(int flag)`, PyRxCore/PyAcadTable.h:52), yet its DS.ARGS describes `row:int, col:int, val:PyAx.AcCellType`. That signature belongs to the unbound `setCellType(int row, int col, PyAcCellType val)` (wrapper at PyRxCore/PyAcadTable.cpp:438-441; SDK `SetCellType(int row, int col, ...)` at M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:53295-53298), and no `setCellType` appears in the pyi. The duplicate registration also shadows the correct 1-arg clearTableStyleOverrides binding at PyRxCore/PyAcadTable.cpp:87.
  Proposed fix: rename line 89 to `.def("setCellType", &PyAcadTable::setCellType, DS.ARGS({ "row:int","col:int","val:PyAx.AcCellType" }))`.
- [BLOCKER] OVERLOAD — PyRxCore/PyAcadTable.cpp:182 (autoScale) vs PyRxCore/PyAcadTable.h:153
  Evidence: DS.ARGS advertises a 3-argument `autoScale(row, col, nContent)`, but the .def targets `&PyAcadTable::autoScale`, the 2-argument overload (PyRxCore/PyAcadTable.h:76), not `autoScale2(int row, int col, int nContent)` (wrapper at PyRxCore/PyAcadTable.cpp:947-950). The 3-argument form is therefore not callable and is absent from the pyi, which lists only the 2-argument autoScale (pyrx/PyAx.pyi:5815).
  Proposed fix: bind line 182 to `&PyAcadTable::autoScale2` and add the 3-argument @overload to the pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadTable.cpp:51-241 (binding chain) vs PyRxCore/PyAcadTable.h:127-134
  Evidence: six declared wrapper methods have implementations (PyRxCore/PyAcadTable.cpp:787-825) but no .def in the chain: `resetCellValue(int row, int col)` (h:127), `isEmpty(int row, int col)` (h:128), `createContent(int row, int col, int nIndex)` (h:129), `moveContent(int row, int col, int nFromIndex, int nToIndex)` (h:130), `deleteContent(int row, int col)` (h:131), and `setValueFromText(int row, int col, int nContent, ...)` (h:134). None appears in the pyi (pyrx/PyAx.pyi:5805-6103).
  Proposed fix: add .def bindings (with DS.ARGS) for the six methods, following the naming/DS patterns of their neighbours.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyAcadTable.cpp:76-77, 131 vs PyRxCore/PyAcadTable.h:41-42, 96
  Evidence: DS.ARGS/pyi name the index parameters misleadingly: `minimumColumnWidth(self, val: int)` (pyrx/PyAx.pyi:5913) and `minimumRowHeight(self, val: int)` (pyrx/PyAx.pyi:5914) vs C++ `minimumColumnWidth(int col)` / `minimumRowHeight(int row)`; and `insertColumns(..., rows: int)` (pyrx/PyAx.pyi:5900) vs C++ `insertColumns(int col, double width, int cols)` — the third parameter is a column count, not rows. Arity/types are correct, so this is arg-name drift only.
  Proposed fix: rename to `col:int`, `row:int`, and `cols:int` in DS.ARGS (regenerate pyi from them).

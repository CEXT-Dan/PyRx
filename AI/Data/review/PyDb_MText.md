---
module: PyDb
class: MText
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:20978
binding: PyRxCore/PyDbMText.cpp:45
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbMText.cpp:99 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbmtext.h:333 (C++/SDK side)
  Evidence: `.def("setColumnType", &PyDbMText::setColumnType, ...)` at PyRxCore/PyDbMText.cpp:99 and the declaration `void setColumnType(AcDbMText::ColumnType val) const;` at PyRxCore/PyDbMText.h:66, but the body at PyRxCore/PyDbMText.cpp:493-496 calls `impObj()->setUseBackgroundColor(val)` instead of `impObj()->setColumnType(val)`. The SDK declares `setColumnType(ColumnType)` at dbmtext.h:333 and the unrelated `setUseBackgroundColor(bool enable)` at dbmtext.h:313; `ColumnType` is a plain enum, so it converts implicitly to `bool` (kNoColumns=0 -> false, others -> true), so the column type is never set and the background-color flag is clobbered instead. The `.pyi` signature at pyrx/PyDb.pyi:21297 matches the intended API.
  Proposed fix: Change PyRxCore/PyDbMText.cpp:495 to `return PyThrowBadEs(impObj()->setColumnType(val));`.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyDbMText.cpp:80 (binding side) vs PyRxCore/PyDbMText.cpp:376-387 (C++/SDK side)
  Evidence: `.def("getBoundingPointsByLine", &PyDbMText::getBoundingPointsByLine, DS.ARGS(6868))` at PyRxCore/PyDbMText.cpp:80, but the `.pyi` declares `def getBoundingPointsByLine(self, /) -> list[PyGe.Point3d]:` at pyrx/PyDb.pyi:21123. The wrapper fills `AcArray<AcGePoint3dArray> data` from the SDK `getBoundingPointsByLine(AcArray<AcGePoint3dArray>&)` at M:\Dev\ArxSdk\ARX2027\inc\dbmtext.h:248 and appends one `Point3dArrayToPyList(item)` per line (PyRxCore/PyDbMText.cpp:384-386), i.e. the runtime value is a list of lists. The `.pyi` docstring at pyrx/PyDb.pyi:21123-21127 itself says "multidimensional array".
  Proposed fix: Change the return annotation in `pyrx/doc_utils/resources/return_types.json` / the regenerated `.pyi` at pyrx/PyDb.pyi:21123 to `list[list[PyGe.Point3d]]`.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyDbMText.cpp:102 (binding side) vs PyRxCore/PyDbMText.cpp:101 (C++/SDK side)
  Evidence: `.def("getColumnCount", &PyDbMText::getColumnCount, DS.ARGS(6900))` at PyRxCore/PyDbMText.cpp:102 reuses doc-id 6900 already used by `.def("setColumnAutoHeight", ..., DS.ARGS({ "auto : bool" }, 6900))` at PyRxCore/PyDbMText.cpp:101. The generated `.pyi` docstring for `getColumnCount` at pyrx/PyDb.pyi:21134-21138 is therefore the setter's text ("Sets whether heights for each dynamic column is equal to the MText height..."), not a getter description. Doc-id 6870 is unoccupied in the getter sequence (6869 `getColumnAutoHeight` at PyRxCore/PyDbMText.cpp:100, 6871 `getColumnFlowReversed` at PyRxCore/PyDbMText.cpp:108). The wrapper body itself at PyRxCore/PyDbMText.cpp:510-515 correctly forwards to `getColumnCount(int&)` at M:\Dev\ArxSdk\ARX2027\inc\dbmtext.h:336.
  Proposed fix: Change the `DS.ARGS` id at PyRxCore/PyDbMText.cpp:102 from 6900 to 6870 and regenerate the `.pyi` docstring.
- [WARNING] MISSING_BINDING — PyRxCore/PyDbMText.cpp:45 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbmtext.h:291 (C++/SDK side)
  Evidence: The `class_<PyDbMText>` chain at PyRxCore/PyDbMText.cpp:45-120, the wrapper declarations at PyRxCore/PyDbMText.h:8-86, and the `.pyi` slice at pyrx/PyDb.pyi:20978-21432 have no `showBorders`/`setShowBorders`, although the SDK declares `bool showBorders() const` at dbmtext.h:291 and `Acad::ErrorStatus setShowBorders(bool enable)` at dbmtext.h:298 (also BRX V27 at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbMText.h:122,92 and GRX27 at M:\Dev\ArxSdk\GRXSDK27\inc\dbmtext.h:187-188).
  Proposed fix: Add `showBorders()`/`setShowBorders(bool)` wrappers forwarding to `AcDbMText::showBorders`/`setShowBorders`, declare them in PyRxCore/PyDbMText.h, bind them in the chain at PyRxCore/PyDbMText.cpp:45, and regenerate the `.pyi`.

---
module: PyBrxCv
class: CvDbStyle
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2218
binding: PyRxCore/PyBrxCvDbLabel.cpp:135
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxCvDbLabel.cpp:204-207 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStyle.h:48 (C++/SDK side)
  Evidence: `.def("lastEditedDate", ...)` at PyRxCore/PyBrxCvDbLabel.cpp:143 and `def lastEditedDate(self, /) -> PyDb.Date` at pyrx/PyBrxCv.pyi:2254 bind `PyBrxCvDbStyle::lastEditedDate()` at PyRxCore/PyBrxCvDbLabel.h:70, but its body at PyRxCore/PyBrxCvDbLabel.cpp:204-207 returns `PyDbDate()` (the default-constructed date) unconditionally and never calls `impObj()`, unlike the sibling `createdDate()` at PyRxCore/PyBrxCvDbLabel.cpp:194-197 which returns `PyDbDate(impObj()->createdDate())`. The SDK declares `AcDbDate lastEditedDate() const;` at BrxCvDbStyle.h:48, so every call returns a fabricated default date instead of the style's last-edited date.
  Proposed fix: Change PyRxCore/PyBrxCvDbLabel.cpp:206 to `return PyDbDate(impObj()->lastEditedDate());`, mirroring `createdDate()`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.cpp:145 (binding side) vs PyRxCore/PyBrxCvDbLabel.h:72 and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStyle.h:51 (C++/SDK side)
  Evidence: `.def("setCreatedBy", ...)` carries `DS.ARGS({ "filter : str" })` at PyRxCore/PyBrxCvDbLabel.cpp:145 and the generated `def setCreatedBy(self, filter: str, /)` at pyrx/PyBrxCv.pyi:2255, but the wrapper parameter is `value` at PyRxCore/PyBrxCvDbLabel.h:72 / PyRxCore/PyBrxCvDbLabel.cpp:214 and the SDK declares `Acad::ErrorStatus setCreatedBy(const AcString& value)` at BrxCvDbStyle.h:51. The call is positional-only (`/`), so runtime behaviour is unaffected, but `filter` misdescribes a setter that stores the creator's name.
  Proposed fix: Change the `DS.ARGS` entry at PyRxCore/PyBrxCvDbLabel.cpp:145 to `"value: str"` (regenerating `pyrx/PyBrxCv.pyi:2255` accordingly).
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:135 (binding side) vs AI/Data/classes_without_tests.json:894-897 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbStyle` is listed in `AI/Data/classes_without_tests.json:894-897` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the findings above, the `class_<PyBrxCvDbStyle>` chain at PyRxCore/PyBrxCvDbLabel.cpp:135-149 matches the `.pyi` slice at pyrx/PyBrxCv.pyi:2218-2255 (three `init<>` arities vs the single defaulted `__init__`, and all seven SDK methods at BrxCvDbStyle.h:42-51), and `displaySetting`/`displaySettings`/`createdDate`/`createdBy`/`lastEditedBy`/`setCreatedBy` forward to the same-named SDK members in order.
  Proposed fix: Add a CAD test exercising the constructors and representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:135-149, including `lastEditedDate` and `setCreatedBy`.

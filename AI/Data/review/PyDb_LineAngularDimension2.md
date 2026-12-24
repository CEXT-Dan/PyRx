---
module: PyDb
class: LineAngularDimension2
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:19923
binding: PyRxCore/PyDbDimension.cpp:1019
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbDimension.cpp:1033 (binding side) vs pyrx/doc_utils/resources/docstrings.json:6164-6167 (C++/SDK side)
  Evidence: `.def("xLine2Start", &PyDb2LineAngularDimension::xLine2Start, DS.ARGS(1223))` at PyRxCore/PyDbDimension.cpp:1033 reuses helpkey 1223, which resolves to `acdb2lineangulardimension__setxline2start` at pyrx/doc_utils/resources/docstrings.json:6140-6142 — the same id correctly used for `setXLine2Start` at PyRxCore/PyDbDimension.cpp:1034. The distinct getter entry `acdb2lineangulardimension__xline2start` is helpkey 1228 at pyrx/doc_utils/resources/docstrings.json:6164-6167, and the generated stub repeats the setter text for the getter at pyrx/PyDb.pyi:20083-20089 ("This function sets the dimension to use pt..."). The wrapper body itself is correct: it forwards to `impObj()->xLine2Start()` at PyRxCore/PyDbDimension.cpp:1119-1122, matching `AcGePoint3d xLine2Start() const` at M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:676.
  Proposed fix: Change the `xLine2Start` binding at PyRxCore/PyDbDimension.cpp:1033 to `DS.ARGS(1228)` and regenerate pyrx/PyDb.pyi.
- [INFO] TEST_GAP — PyRxCore/PyDbDimension.cpp:1019 (binding side) vs AI/Data/classes_without_tests.json:1450-1453 (C++/SDK side)
  Evidence: `PyDb.LineAngularDimension2` is listed in AI/Data/classes_without_tests.json:1450-1453 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the helpkey above, the layers agree: the 7 `init` overloads at PyRxCore/PyDbDimension.cpp:1020-1026 match the `@overload` set at pyrx/PyDb.pyi:19924-19998 and the constructors at PyRxCore/PyDbDimension.cpp:1046-1087 / PyRxCore/PyDbDimension.h:151-174 in arity, types, and order (the `(id)` form delegating to `kForRead`); all 12 instance methods and 4 statics at PyRxCore/PyDbDimension.cpp:1027-1042 match pyrx/PyDb.pyi:20000-20089 and forward to the same-named `AcDb2LineAngularDimension` members at M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:664-681, with setters returning `Acad::ErrorStatus` wrapped via `PyThrowBadEs`. The `_BRXTARGET270` guard throwing `PyNotimplementedByHost` for `extArcOn`/`setExtArcOn` at PyRxCore/PyDbDimension.cpp:1139-1155 is justified: the BRX V27 SDK header at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDb2LineAngularDimension.h:19-28 declares neither method, while ARX2027 does at M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:680-681.
  Proposed fix: Add a dedicated CAD test for `LineAngularDimension2` covering the point-based and id-based constructors, all `xLine*`/`arcPoint` getters and setters, `extArcOn`/`setExtArcOn`, and the static `desc`/`cast`/`cloneFrom`/`className` helpers.

---
module: PyDb
class: AssocVariable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:3481
binding: PyRxCore/PyDbAssocAction.cpp:1436
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyDbAssocAction.cpp:1456 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocVariable.h:235 (C++/SDK side)
  Evidence: `.def("setDescription", &PyDbAssocVariable::setDescription, DS.ARGS())` at PyRxCore/PyDbAssocAction.cpp:1456 binds the wrapper with an empty doc-arg list and the `.pyi` declares `def setDescription(self, /) -> None` with no parameter at pyrx/PyDb.pyi:3532, but the wrapper requires `const std::string& newDescription` at PyRxCore/PyDbAssocAction.h:338 and forwards it at PyRxCore/PyDbAssocAction.cpp:1592-1595 to SDK `setDescription(const AcString& newDescription)` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocVariable.h:235 (same in BRX V27 at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbAssocVariable.h:35). `DS.ARGS` returns only a doc string (PyRxCore/PyDocString.h:8-9), so a zero-argument call per the stub fails overload resolution.
  Proposed fix: Change the `.pyi` to `setDescription(self, newDescription: str, /)` and the binding to `DS.ARGS({ "newDescription:str" })` at PyRxCore/PyDbAssocAction.cpp:1456.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyDbAssocAction.cpp:1426-1428 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocVariable.h:242 (C++/SDK side)
  Evidence: The `setIsMergeableOverloads` doc string at PyRxCore/PyDbAssocAction.cpp:1426-1428 and the `.pyi` at pyrx/PyDb.pyi:3546-3548 type the third parameter as `mergeableVariableName: bool`, but `.def("setIsMergeable", &PyDbAssocVariable::setIsMergeable2, ...)` at PyRxCore/PyDbAssocAction.cpp:1461 binds a wrapper taking `const std::string& mergeableVariableName` at PyRxCore/PyDbAssocAction.h:344 and forwarding `utf8_to_wstr(mergeableVariableName).c_str()` at PyRxCore/PyDbAssocAction.cpp:1617-1620 to SDK `setIsMergeable(bool isMerg, bool mustMerg = false, const AcString& mergeableVariableName = AcString())` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocVariable.h:242 (same in BRX V27 at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbAssocVariable.h:40). A `bool` cannot convert to `std::string`, so the documented call fails at runtime.
  Proposed fix: Change `mergeableVariableName: bool` to `mergeableVariableName: str` in `setIsMergeableOverloads` at PyRxCore/PyDbAssocAction.cpp:1428 and in the `.pyi` at pyrx/PyDb.pyi:3547.
- [WARNING] DEFAULT — PyRxCore/PyDbAssocAction.cpp:1460-1461 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocVariable.h:242 (C++/SDK side)
  Evidence: Only 1- and 3-argument forms are bound at PyRxCore/PyDbAssocAction.cpp:1460-1461, and the `.pyi` overload set at pyrx/PyDb.pyi:3543-3550 likewise exposes only arities {1, 3}, but the SDK defaults both trailing parameters (`mustMerg = false`, `mergeableVariableName = AcString()`) at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocVariable.h:242, so a 2-argument `setIsMergeable(isMerg, mustMerg)` call is valid in C++ and fails overload resolution in Python.
  Proposed fix: Add a 2-argument `setIsMergeable` overload (or bind `setIsMergeable2` with `arg("mustMerg")` / `arg("mergeableVariableName")` defaults) and add the corresponding `.pyi` overload.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:1158-1161 (binding side) vs PyRxCore/PyDbAssocAction.cpp:1436 (C++/SDK side)
  Evidence: `PyDb.AssocVariable` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1158-1161 and has no entry in `tested_classes.json`; the binding chain at PyRxCore/PyDbAssocAction.cpp:1436 therefore has no CAD test coverage. Context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `setDescription`, `setIsMergeable`, `setExpression`, and `evaluateExpression` at PyRxCore/PyDbAssocAction.cpp:1436-1469.

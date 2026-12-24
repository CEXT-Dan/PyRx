---
module: PyDb
class: AssocValueDependency
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:3446
binding: PyRxCore/PyDbAssocAction.cpp:547
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbAssocAction.cpp:558 vs PyRxCore/PyDbAssocAction.cpp:625-628
  Evidence: `.def("desc", &PyDbAssocValueDependency::desc, ...)` at PyRxCore/PyDbAssocAction.cpp:558 and the `.pyi` at pyrx/PyDb.pyi:3463-3467 present `desc()` as this class's descriptor, but C++ does `return PyRxClass(AcDbAssocAction::desc(), false);` at PyRxCore/PyDbAssocAction.cpp:627. The SDK declares `ACDB_DECLARE_MEMBERS(AcDbAssocValueDependency)` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocValueDependency.h:33, so `AcDbAssocValueDependency::desc()` exists; the same `AcDbAssocAction::desc()` return is correct only in `PyDbAssocAction::desc()` at PyRxCore/PyDbAssocAction.cpp:1220-1222. `className()` correctly returns `"AcDbAssocValueDependency"` at PyRxCore/PyDbAssocAction.cpp:630-633, confirming the `desc()` body is a copy-paste from `AssocAction`.
  Proposed fix: Change PyRxCore/PyDbAssocAction.cpp:627 to `return PyRxClass(AcDbAssocValueDependency::desc(), false);`.
- [INFO] TEST_GAP — PyRxCore/PyDbAssocAction.cpp:547 vs AI/Data/classes_without_tests.json:1154-1157
  Evidence: `PyDb.AssocValueDependency` is listed in AI/Data/classes_without_tests.json:1154-1157 and has no entry in `tested_classes.json`; the binding chain at PyRxCore/PyDbAssocAction.cpp:547-561 therefore has no CAD test coverage. Context only, not a defect by itself.
  Proposed fix: Add a dedicated CAD test covering `desc()`/`className()`, `valueName()`/`setValueName()`, and `getDependentOnObjectValue()`/`setDependentOnObjectValue()`.

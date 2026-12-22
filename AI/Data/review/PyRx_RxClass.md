---
module: PyRx
class: RxClass
verdict: FINDINGS
pyi: pyrx/PyRx.pyi:113
binding: PyRxCore/PyRxObject.cpp:193
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyRxObject.cpp:199 (binding side) vs PyRxCore/PyRxObject.h:138 (C++/SDK side)
  Evidence: `.def("queryX", &PyRxObject::queryX, ...)` at PyRxCore/PyRxObject.cpp:199 binds the base-class wrapper, so the `PyRxClass::queryX` declared at PyRxCore/PyRxObject.h:138 and defined at PyRxCore/PyRxObject.cpp:230-236 is never bound and is dead code. The two bodies differ in receiver type: `PyRxObject::queryX` at PyRxCore/PyRxObject.cpp:152-158 calls `impObj()->queryX(...)` on an `AcRxObject*`, statically resolving to the non-virtual `AcRxObject::queryX` at M:\Dev\ArxSdk\ARX2025\inc\rxobject.h:48, whereas `PyRxClass::queryX` calls it on an `AcRxClass*`, resolving to `AcRxClass::queryX` at M:\Dev\ArxSdk\ARX2025\inc\rxclass.h:45. The `.pyi` at pyrx/PyRx.pyi:164-173 describes the `AcRxClass` protocol-extension walk, and the null-check/error handling in both wrappers is identical, so this is a wrong-function shadow rather than an observable signature change.
  Proposed fix: Change the binding at PyRxCore/PyRxObject.cpp:199 to `.def("queryX", &PyRxClass::queryX, DS.ARGS({ "protocolClass : PyRx.RxClass" }, 15288))`; no `.pyi` change is needed.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyRxObject.cpp:194 (binding side) vs M:\Dev\ArxSdk\ARX2025\inc\rxclass.h:55 (C++/SDK side)
  Evidence: `.def("isDerivedFrom", &PyRxClass::isDerivedFrom, DS.ARGS({ "other : PyRx.RxClass" }, 15281))` at PyRxCore/PyRxObject.cpp:194 is an instance method, and the wrapper at PyRxCore/PyRxObject.cpp:210-213 calls the single-argument instance `AcRxClass::isDerivedFrom(const AcRxClass*) const` at M:\Dev\ArxSdk\ARX2025\inc\rxclass.h:55. Helpkey 15281 at pyrx/doc_utils/resources/docstrings.json:76430-76432 (reproduced in the `.pyi` at pyrx/PyRx.pyi:149-152) instead describes a "Static method for checking if first (left) class arg is derived from second (right) one", which matches the distinct two-argument static overload at M:\Dev\ArxSdk\ARX2025\inc\rxclass.h:68, not the bound call.
  Proposed fix: Drop helpkey 15281 for this binding (keep `DS.ARGS({ "other : PyRx.RxClass" })`) or add an instance/single-argument doc id describing receiver-vs-`other` semantics, and regenerate the `.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyRxObject.cpp:193 (binding side) vs AI/Data/classes_without_tests.json:2282-2285 (C++/SDK side)
  Evidence: `PyRx.RxClass` is listed in `classes_without_tests.json` (AI/Data/classes_without_tests.json:2282-2285) and absent from `tested_classes.json`; the binding chain at PyRxCore/PyRxObject.cpp:193-202 covers `appName`, `className`, `desc`, `dxfName`, `isDerivedFrom`, `myParent`, `name`, and `queryX` with no test coverage. This is context only, not a defect.
  Proposed fix: Add tests for `RxClass.desc()`, `name()`, `appName()`, `dxfName()`, `myParent()`, and `isDerivedFrom()` against a known class descriptor.

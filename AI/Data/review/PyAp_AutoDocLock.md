---
module: PyAp
class: AutoDocLock
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:153
binding: PyRxCore/PyApDocManager.cpp:733
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyApDocManager.cpp:733 (binding side) vs AI/Data/classes_without_tests.json:2-5 (C++/SDK side)
  Evidence: `PyAp.AutoDocLock` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2-5 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>()` at PyRxCore/PyApDocManager.cpp:734 and `init<const PyApDocument&>` with `DS.ARGS({ "docToLock: PyAp.Document = ..." }, 120)` at PyRxCore/PyApDocManager.cpp:735 match the single optional-argument `__init__(self, docToLock: PyAp.Document = ..., /)` at pyrx/PyAp.pyi:154 and the constructors at PyRxCore/PyApDocManager.h:181-182; `doc` at PyRxCore/PyApDocManager.cpp:736 matches `doc(self, /) -> Document` at pyrx/PyAp.pyi:169 and `PyApDocument doc() const` at PyRxCore/PyApDocManager.h:184, returning `PyApDocument(impObj())` at PyRxCore/PyApDocManager.cpp:771-774; static `className` at PyRxCore/PyApDocManager.cpp:737 matches `@staticmethod def className() -> str` at pyrx/PyAp.pyi:167-168 and returns `"AutoDocLock"` at PyRxCore/PyApDocManager.cpp:776-779. The `PyAutoDocLockImp` bodies at PyRxCore/PyApDocManager.cpp:741-759 use the correct receiver/member for both overloads: default construction via `curDoc()` (SDK `curDoc()` returns `acDocManager->curDocument()` at M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:480), then `disableDocumentActivation()` and `lockDocument(pDoc)` with the SDK default `AcAp::kWrite` at M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:414 and M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:285-289, and destruction via `enableDocumentActivation()` and `unlockDocument(pDoc)` at M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:415 and M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:290.
  Proposed fix: Add a CAD test exercising `AutoDocLock()`, `AutoDocLock(doc)`, `doc()`, and static `className()`.

---
module: PyAp
class: DocManagerReactor
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:462
binding: PyRxCore/PyApDocManager.cpp:13
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyApDocManager.cpp:20 (binding side) vs PyRxCore/PyApDocManager.h:49 (C++/SDK side)
  Evidence: pyi says `documentLockModeWillChange(myCurMode, myNewMode, curMode, globalCmdName)` with 4 params at pyrx/PyAp.pyi:529, and `.def` DS.ARGS lists the same 4 params at PyRxCore/PyApDocManager.cpp:20; C++ does `documentLockModeWillChangeWr(PyApDocument& doc, myCurrentMode, myNewMode, currentMode, pGlobalCmdName)` (5 params) at PyRxCore/PyApDocManager.h:49, the SDK override takes `AcApDocument*` first at M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:211, and the dispatch passes `doc` first at PyRxCore/PyApDocManager.cpp:87.
  Proposed fix: Add `doc : Document` as the first DS.ARGS entry at PyRxCore/PyApDocManager.cpp:20 and regenerate pyrx/PyAp.pyi:529 so the stub shows 5 parameters.
- [WARNING] MISSING_BINDING — PyRxCore/PyApDocManager.cpp:13 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:241 (C++/SDK side)
  Evidence: `.def` chain at PyRxCore/PyApDocManager.cpp:13 has no `documentTitleUpdated`, the wrapper class has no override or `Wr` forwarder at PyRxCore/PyApDocManager.h:14, and pyrx/PyAp.pyi:460 has no `documentTitleUpdated`; C++ SDK does `virtual void documentTitleUpdated(AcApDocument*)` at M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:241 (also ARX2020/ARX2027).
  Proposed fix: Add a `documentTitleUpdated` override plus `documentTitleUpdatedWr` forwarder and a `.def("documentTitleUpdated", ...)` entry, following the pattern of the other callbacks.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyAp.pyi:475 (binding side) vs PyRxCore/PyApDocManager.h:65 (C++/SDK side)
  Evidence: pyi says `documentActivationModified(doc: bool)` at pyrx/PyAp.pyi:475 and DS.ARGS lists `"doc : bool"` at PyRxCore/PyApDocManager.cpp:26; C++ does `documentActivationModifiedWr(bool bActivation)` at PyRxCore/PyApDocManager.h:65 and the SDK takes `bool bActivation` at M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:234. Arity and type are correct, but the name `doc` wrongly implies a Document parameter.
  Proposed fix: Rename the DS.ARGS/pyi parameter to `bActivation : bool`.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyAp.pyi:503 (binding side) vs PyRxCore/PyApDocManager.h:47 (C++/SDK side)
  Evidence: pyi says `documentDestroyed(doc: str)` at pyrx/PyAp.pyi:503 and DS.ARGS lists `"doc : str"` at PyRxCore/PyApDocManager.cpp:18; C++ does `documentDestroyedWr(const std::string& fileName)` at PyRxCore/PyApDocManager.h:47 and the SDK takes `const ACHAR* fileName` at M:\Dev\ArxSdk\ARX2028\inc\acdocman.h:205. Arity and type are correct, but the name `doc` wrongly implies a Document parameter.
  Proposed fix: Rename the DS.ARGS/pyi parameter to `fileName : str`.
- [INFO] TEST_GAP — PyRxCore/PyApDocManager.cpp:13 (binding side) vs AI/Data/classes_without_tests.json:14 (C++/SDK side)
  Evidence: No test covers this class; AI/Data/classes_without_tests.json:14 lists `PyAp` / `DocManagerReactor` at AI/Data/classes_without_tests.json:16, while the binding chain is at PyRxCore/PyApDocManager.cpp:13.
  Proposed fix: Add a CAD test exercising addReactor/removeReactor and at least one override callback; context only, not a defect by itself.

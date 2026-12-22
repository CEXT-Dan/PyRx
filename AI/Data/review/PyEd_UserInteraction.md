---
module: PyEd
class: UserInteraction
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:2696
binding: PyRxCore/PyEdUserInteraction.cpp:92
---
## Findings
- [BLOCKER] DEFAULT — PyRxCore/PyEdUserInteraction.cpp:94 (binding side) vs PyRxCore/PyEdUserInteraction.h:63 (C++/SDK side)
  Evidence: pyi says `isPrompting: bool = True` at pyrx/PyEd.pyi:2697 and `DS.ARGS` claims `"isPrompting:bool=True"` at PyRxCore/PyEdUserInteraction.cpp:94, but `DS.ARGS` returns only a docstring (`const char*`, PyRxCore/PyDocString.cpp:18) and no `arg()` default is supplied; C++ `PyEdUserInteraction(PyApDocument&, bool)` at PyRxCore/PyEdUserInteraction.h:63 / PyRxCore/PyEdUserInteraction.cpp:108 requires both arguments, and the only other binding is `init<>()` at PyRxCore/PyEdUserInteraction.cpp:93. A one-argument call `UserInteraction(doc)` therefore fails overload resolution.
  Proposed fix: Add a one-argument `PyApDocument&` constructor/overload delegating to `beginUserInteraction(pDocument.impObj(), true)` (or an `arg("isPrompting")` default on the existing `init`), bind it, and regenerate pyrx/PyEd.pyi:2697.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyEd.pyi:2697 (binding side) vs PyRxCore/PyEdUserInteraction.cpp:94 (C++/SDK side)
  Evidence: pyi says `doc: PyAp.Document = "current"` at pyrx/PyEd.pyi:2697 and `DS.ARGS` claims `"doc:PyAp.Document='current'"` at PyRxCore/PyEdUserInteraction.cpp:94, but the binding requires a `PyApDocument&` and no converter/overload accepts the string `"current"` — `PyApDocument` is an ordinary `no_init` class at PyRxCore/PyApDocument.cpp:27. The current-document case is only reachable by omitting the argument entirely via `init<>()` at PyRxCore/PyEdUserInteraction.cpp:93, which calls `acDocManagerPtr()->curDocument()` at PyRxCore/PyEdUserInteraction.cpp:100.
  Proposed fix: Remove the `="current"` default from pyrx/PyEd.pyi:2697 and the `DS.ARGS` entry at PyRxCore/PyEdUserInteraction.cpp:94 (keeping the no-arg overload), or add a string/`"current"`-handling overload/converter for `PyApDocument`.
- [INFO] TEST_GAP — PyRxCore/PyEdUserInteraction.cpp:92 (binding side) vs AI/Data/classes_without_tests.json:1896 (C++/SDK side)
  Evidence: No test covers this class; AI/Data/classes_without_tests.json:1894-1897 lists `PyEd` / `UserInteraction`, while the binding chain is at PyRxCore/PyEdUserInteraction.cpp:92.
  Proposed fix: Add a CAD test exercising `UserInteraction()`, `UserInteraction(doc)`, and `UserInteraction(doc, isPrompting)`; context only, not a defect by itself.

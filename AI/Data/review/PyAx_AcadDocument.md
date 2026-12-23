---
module: PyAx
class: AcadDocument
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3535
binding: PyRxCore/PyAcadApplication.cpp:1623
---
## Findings
- [WARNING] EXTRA_BINDING — PyRxCore/PyAcadApplication.cpp:1687 (binding side) vs PyRxCore/PyAcadApplication.h:495 (C++/SDK side)
  Evidence: `endUndoMark` is registered twice with identical text at PyRxCore/PyAcadApplication.cpp:1686 and :1687 (`.def("endUndoMark", &PyAcadDocument::endUndoMark, DS.ARGS())`), but there is a single declaration at PyRxCore/PyAcadApplication.h:495, a single implementation at PyRxCore/PyAcadApplication.cpp:2125-2128 calling `impObj()->EndUndoMark()`, and a single `def endUndoMark(self, /)` at pyrx/PyAx.pyi:3560. The second registration merely overwrites the first; it has no functional effect but is redundant.
  Proposed fix: Delete the duplicate `.def("endUndoMark", ...)` at PyRxCore/PyAcadApplication.cpp:1687 and keep the one at :1686.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadApplication.cpp:1692 (binding side) vs PyRxCore/PyAcadApplication.h:465 (C++/SDK side)
  Evidence: The `class_<PyAcadDocument>` chain at PyRxCore/PyAcadApplication.cpp:1623-1692 has no `.def("newDoc", ...)` and pyrx/PyAx.pyi:3535-3619 has no `newDoc`, but the wrapper is implemented: `PyAcadDocument newDoc(const std::string& path) const` at PyRxCore/PyAcadApplication.h:465 / PyRxCore/PyAcadApplication.cpp:1865-1868 forwards to `PyIAcadDocumentImpl::New` at PyRxCore/PyAcadApplicationImpl.h:257 / PyRxCore/PyAcadApplicationImpl.cpp:1420-1427, which calls the SDK `New(BSTR TemplateFileName, IAcadDocument **pDocObj)` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:111170-111172. Unlike `getRawPtr` (PyRxCore/PyAcadApplication.h:499), which is used internally at PyRxCore/PyApDocument.cpp:276, `newDoc` has no other caller.
  Proposed fix: Add `.def("newDoc", &PyAcadDocument::newDoc, DS.ARGS({ "path:str" }))` to the chain at PyRxCore/PyAcadApplication.cpp:1623 and regenerate pyrx/PyAx.pyi:3535 so the stub gains `def newDoc(self, path: str, /) -> AcadDocument: ...`, or remove the dead wrapper if the `New` operation is intentionally not exposed.
- [WARNING] DEFAULT — PyRxCore/PyAcadApplication.cpp:1672 (binding side) vs PyRxCore/PyAcadApplication.h:481 (C++/SDK side)
  Evidence: The last `close` overload is bound as `.def("close", &PyAcadDocument::close3, DS.ARGS({ "save_changes:bool=False", "file_name:str = ..." }))` at PyRxCore/PyAcadApplication.cpp:1672, and pyrx/PyAx.pyi:3558 mirrors it as a single `def close(self, save_changes: bool = False, file_name: str = ..., /)`. But `close3(bool saveChanges, const std::string& fileName)` at PyRxCore/PyAcadApplication.h:481 (implemented at PyRxCore/PyAcadApplication.cpp:2055-2058) takes both parameters as required, and the `.def` supplies no `arg(...) = ...` defaults — `DS.ARGS` is docstring-only. The 0- and 1-argument forms work only because the separate `close1`/`close2` overloads at PyRxCore/PyAcadApplication.cpp:1670-1671 cover the reduced arities.
  Proposed fix: Split pyrx/PyAx.pyi:3558 into `@overload` signatures for `close()`, `close(save_changes: bool)`, and `close(save_changes: bool, file_name: str)`, and either drop the `= False` / `= ...` claims from the `DS.ARGS` at PyRxCore/PyAcadApplication.cpp:1672 or give the `close3` `.def` real `arg("save_changes") = false` / `arg("file_name")` defaults.

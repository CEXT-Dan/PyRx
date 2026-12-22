---
module: PyAp
class: Document
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:557
binding: PyRxCore/PyApDocument.cpp:27
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyApDocument.cpp:27 (binding side) vs PyRxCore/PyApDocument.h:33 (C++/SDK side)
  Evidence: The `class_<PyApDocument>` chain at PyRxCore/PyApDocument.cpp:27-62 has no `.def("isReadOnly", ...)` and the `.pyi` slice at pyrx/PyAp.pyi:557-703 has no `isReadOnly`, but the wrapper is already implemented: `bool isReadOnly() const` at PyRxCore/PyApDocument.h:33 forwards to `impObj()->isReadOnly()` at PyRxCore/PyApDocument.cpp:159-162, matching `virtual bool isReadOnly() const = 0` at M:\Dev\ArxSdk\ARX2027\inc\acdocman.h:148 (also `M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcAp\AcApDocument.h:73`). It is the only method declared in PyRxCore/PyApDocument.h:23-57 with no binding. A ready doc entry exists unused at pyrx/doc_utils/resources/docstrings.json:799-803 (helpkey 155, `acapdocument__isreadonly`).
  Proposed fix: Add `.def("isReadOnly", &PyApDocument::isReadOnly, DS.ARGS(155))` to the chain at PyRxCore/PyApDocument.cpp:27 and regenerate pyrx/PyAp.pyi:557 so the stub gains `def isReadOnly(self, /) -> bool: ...`.

---
module: PyAp
class: DocumentIterator
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:705
binding: PyRxCore/PyApApplication.cpp:100
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyApApplication.cpp:100 (binding side) vs AI/Data/classes_without_tests.json:18 (C++/SDK side)
  Evidence: `PyAp.DocumentIterator` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:18-21 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyApApplication.cpp:100 matches the non-instantiable `__init__` docstring at pyrx/PyAp.pyi:706-710; `__iter__` at PyRxCore/PyApApplication.cpp:101 binds `Document_Iterator::iter()` returning `*this` at PyRxCore/PyApApplication.cpp:93 with `return_internal_reference<>()`, matching `__iter__() -> DocumentIterator` at pyrx/PyAp.pyi:711; `__next__` at PyRxCore/PyApApplication.cpp:102 binds `Document_Iterator::next()` at PyRxCore/PyApApplication.cpp:81-91, which checks `done()`, returns `PyApDocument(document())`, then calls `step()`, matching `__next__() -> Document` at pyrx/PyAp.pyi:712 (PyApDocument ctor at PyRxCore/PyApDocument.h:19, SDK `done()`/`step()`/`document()` at M:\Dev\ArxSdk\ARX2027\inc\acdocman.h:251-253 and `newAcApDocumentIterator()` at M:\Dev\ArxSdk\ARX2027\inc\acdocman.h:285, used in the constructor at PyRxCore/PyApApplication.cpp:78); `__reduce__` at pyrx/PyAp.pyi:713 is inherited and not shadowed by this class's own chain.
  Proposed fix: Add a CAD test iterating `PyAp.Application()` (via `__iter__` at PyRxCore/PyApApplication.cpp:140) and consuming `DocumentIterator` with `__iter__`/`__next__` until `StopIteration`.

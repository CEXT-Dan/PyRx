---
module: PyDb
class: DictionaryIterator
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:11328
binding: PyRxCore/PyDbDictionary.cpp:37
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbDictionary.cpp:37 (binding side) vs AI/Data/classes_without_tests.json:1239 (C++/SDK side)
  Evidence: `PyDb.DictionaryIterator` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1239-1241 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyDbDictionary.cpp:37 matches the non-instantiable `__init__` docstring at pyrx/PyDb.pyi:11329-11333; `__iter__` at PyRxCore/PyDbDictionary.cpp:38 binds `Dictionary_Iterator::iter()` returning `*this` at PyRxCore/PyDbDictionary.cpp:30 with `return_internal_reference<>()`, matching `__iter__() -> DictionaryIterator` at pyrx/PyDb.pyi:11334; `__next__` at PyRxCore/PyDbDictionary.cpp:39 binds `Dictionary_Iterator::next()` at PyRxCore/PyDbDictionary.cpp:18-29, which checks `done()`, captures `name()` then `objectId()`, then calls `next()`, matching `__next__() -> tuple[str, PyDb.ObjectId]` at pyrx/PyDb.pyi:11335 (`PyDbObjectId(const AcDbObjectId&)` at PyRxCore/PyDbObjectId.h:14, SDK `name()`/`objectId()`/`done()`/`next()` at M:\Dev\ArxSdk\ARX2026\inc\dbdict.h:67,85,87,88 and `newIterator()` at M:\Dev\ArxSdk\ARX2026\inc\dbdict.h:172, used in the constructor at PyRxCore/PyDbDictionary.cpp:13-16); `__reduce__` at pyrx/PyDb.pyi:11336 is not shadowed by this class's own chain.
  Proposed fix: Add a CAD test iterating `PyDb.Dictionary` (via `__iter__` at PyRxCore/PyDbDictionary.cpp:74) and consuming `DictionaryIterator` with `__iter__`/`__next__` until `StopIteration`.

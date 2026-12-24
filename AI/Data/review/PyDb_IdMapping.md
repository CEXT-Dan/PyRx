---
module: PyDb
class: IdMapping
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:18541
binding: PyRxCore/PyDbIdMapping.cpp:109
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbIdMapping.cpp:117 (binding side) vs pyrx/doc_utils/resources/docstrings.json:27959 (C++/SDK side)
  Evidence: `.def("origDb", &PyDbIdMapping::origDb, DS.ARGS(5585))` at PyRxCore/PyDbIdMapping.cpp:117 reuses helpkey 5585, already used for `destDb` at PyRxCore/PyDbIdMapping.cpp:115. Helpkey 5585 resolves to `acdbidmapping__destdb` at pyrx/doc_utils/resources/docstrings.json:27950-27952, while the distinct `acdbidmapping__origdb` entry is helpkey 5587 at pyrx/doc_utils/resources/docstrings.json:27959-27962. The generated stub repeats the destDb text for `origDb` at pyrx/PyDb.pyi:18591-18596 (cf. `destDb` at pyrx/PyDb.pyi:18573-18578). The wrapper body at PyRxCore/PyDbIdMapping.cpp:188-192 correctly forwards to `impObj()->origDb(db)`, distinct from `destDb` at PyRxCore/PyDbIdMapping.cpp:181-185, matching SDK `origDb(AcDbDatabase*& db) const` at M:\Dev\ArxSdk\ARX2027\inc\dbidmap.h:72 (vs `destDb` at :70), so only the doc-id attribution is wrong.
  Proposed fix: Change PyRxCore/PyDbIdMapping.cpp:117 to `DS.ARGS(5587)` and regenerate `pyrx/PyDb.pyi`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbIdMapping.cpp:120 (binding side) vs pyrx/doc_utils/resources/docstrings.json:27890 (C++/SDK side)
  Evidence: `.def("idPairs", &PyDbIdMapping::idPairs, DS.ARGS(5573))` at PyRxCore/PyDbIdMapping.cpp:120 uses helpkey 5573, which resolves to `acdbidmappingiter__getmap` at pyrx/doc_utils/resources/docstrings.json:27890-27892 — the iterator method at M:\Dev\ArxSdk\ARX2027\inc\dbidmap.h:98, not an `AcDbIdMapping` method. The generated stub therefore documents `idPairs` as "Fills idPair in with the data from the AcDbIdPair object the iterator is currently looking at" at pyrx/PyDb.pyi:18586-18589, although the wrapper at PyRxCore/PyDbIdMapping.cpp:210-222 returns a `boost::python::list` of all `PyIdPair` entries collected via `AcDbIdMappingIter`. No `acdbidmapping__idpairs` docstring entry exists. Runtime signature is unaffected; only the doc-id attribution is wrong.
  Proposed fix: Drop the helpkey from this binding — `DS.ARGS()` — or add a dedicated `acdbidmapping__idpairs` docstring entry describing the returned list, then regenerate `pyrx/PyDb.pyi`.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:1402 (binding side) vs PyRxCore/PyDbIdMapping.cpp:109 (C++/SDK side)
  Evidence: `PyDb.IdMapping` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:1402-1405 and has no entry in `AI/Data/tested_classes.json`; the binding chain at PyRxCore/PyDbIdMapping.cpp:109-121 therefore has no CAD test coverage. Context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the `IdMapping` bindings at PyRxCore/PyDbIdMapping.cpp:109-121.

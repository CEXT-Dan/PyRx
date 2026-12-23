---
module: PyDb
class: AlignedDimension
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:2440
binding: PyRxCore/PyDbDimension.cpp:1365
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbDimension.cpp:1384 vs pyrx/doc_utils/resources/docstrings.json:41570
  Evidence: `.def("setJogSymbolPosition", &PyDbAlignedDimension::setJogSymbolPosition, DS.ARGS({ "jog_symbol_point : PyGe.Point3d" }, 8309))` at PyRxCore/PyDbDimension.cpp:1384 uses helpkey 8309, which resolves to `acdbrotateddimension__setjogsymbolposition` at pyrx/doc_utils/resources/docstrings.json:41570-41572 — the same id correctly used for `PyDbRotatedDimension::setJogSymbolPosition` at PyRxCore/PyDbDimension.cpp:2544. There is no `acdbaligneddimension__setjogsymbolposition` entry in pyrx/doc_utils/resources/docstrings.json; every other AlignedDimension binding uses its own 1414-1427 entry (pyrx/doc_utils/resources/docstrings.json:7095-7161), and the wrapper body at PyRxCore/PyDbDimension.cpp:1499-1506 correctly forwards to `impObj()->setJogSymbolPosition(pt)` matching the SDK at M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:562-563. The propagated pyi docstring at pyrx/PyDb.pyi:2580-2583 happens to contain the same generic sentence, so only the doc-id attribution is wrong, not the runtime signature.
  Proposed fix: Drop the helpkey from this binding — `DS.ARGS({ "jog_symbol_point : PyGe.Point3d" })` — or add a dedicated `acdbaligneddimension__setjogsymbolposition` docstring entry and use its id; then regenerate the `.pyi`.

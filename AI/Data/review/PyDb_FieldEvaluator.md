---
module: PyDb
class: FieldEvaluator
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:16182
binding: PyRxCore/PyDbField.cpp:381
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyDbField.cpp:382 (binding side) vs pyrx/PyDb.pyi:16183 (pyi side)
  Evidence: pyi says `def __init__(self, /) -> None` (no arguments) at pyrx/PyDb.pyi:16183, but `.def(init<const std::string&, const std::string&>())` at PyRxCore/PyDbField.cpp:382 requires two strings, matching the C++ constructor `PyDdFieldEvaluator(const std::string& name, const std::string& evalName)` at PyRxCore/PyDbField.h:70. The other bindings in the chain (evaluate/compile/initialize/format/beginEvaluateFields/endEvaluateFields/getName/getEvalName/className) match the pyi in name, order, and return type.
  Proposed fix: Change pyrx/PyDb.pyi:16183 to `def __init__(self, name: str, evalName: str, /) -> None` and document the bare `init<>` at PyRxCore/PyDbField.cpp:382 with named arguments instead of leaving it undocumented.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbField.cpp:519-535 (wrapper side) vs PyRxCore/PyDbField.h:85-86 (C++ side)
  Evidence: `PyDdFieldEvaluator::format` calls `formatWr(pyfield)` three times (PyRxCore/PyDbField.cpp:526, 529, 532), and each `formatWr` re-dispatches the Python override via `get_override("format")` (PyRxCore/PyDbField.cpp:541-542), so a Python `format` override runs three times per SDK call. Emptiness is checked on the first result (`resut`, line 526) but `sValue` is assigned from the second or third invocation, so a side-effecting or non-deterministic override can return `eOk` with a different/empty string than the one checked. The header declares a single `format(AcDbField*, AcString&)` override (PyRxCore/PyDbField.h:85) backed by `formatWr` (PyRxCore/PyDbField.h:86), matching the SDK `format(AcDbField*, AcString&)` at M:\Dev\ArxSdk\ARX2021\inc\AcField.h:61-62.
  Proposed fix: Call `formatWr(pyfield)` once in `PyDdFieldEvaluator::format`, assign `sValue` from that single result, and return `eOk` iff it is non-empty (preserving the current empty-result `eNotImplemented` fallback).
- [INFO] TEST_GAP — PyRxCore/PyDbField.cpp:381 (binding side) vs AI/Data/classes_without_tests.json:1322-1329 (test inventory side)
  Evidence: `PyDb.FieldEvaluator` is listed in AI/Data/classes_without_tests.json:1322-1329 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test constructing `FieldEvaluator(name, evalName)` and overriding `evaluate`/`compile`/`format`/`initialize` to exercise the dispatch in PyRxCore/PyDbField.cpp:410-552.

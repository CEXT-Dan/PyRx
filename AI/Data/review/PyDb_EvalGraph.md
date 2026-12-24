---
module: PyDb
class: EvalGraph
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:14963
binding: PyRxCore/PyDbGraph.cpp:678
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbGraph.cpp:694 (binding side) vs PyRxCore/PyDbGraph.cpp:801 (C++/SDK side)
  Evidence: pyi says `EvalGraph.desc()` returns the `PyRx.RxClass` for `EvalGraph` at pyrx/PyDb.pyi:14987-14988 and `.def("desc", &PyDbEvalGraph::desc)` binds `PyDbEvalGraph::desc` at PyRxCore/PyDbGraph.cpp:694, but the wrapper body returns `PyRxClass(AcDbEvalExpr::desc(), false)` at PyRxCore/PyDbGraph.cpp:799-802 — the sibling `AcDbEvalExpr` descriptor, copied verbatim from `PyDbEvalExpr::desc()` at PyRxCore/PyDbEval.cpp:871-874. The SDK declares `class AcDbEvalGraph : public AcDbObject` with `ACDB_DECLARE_MEMBERS(AcDbEvalGraph)` (generating `AcDbEvalGraph::desc()`) at M:\Dev\ArxSdk\ARX2027\inc\dbeval.h:661-677.
  Proposed fix: Change PyRxCore/PyDbGraph.cpp:801 to `return PyRxClass(AcDbEvalGraph::desc(), false);`.
- [INFO] TEST_GAP — PyRxCore/PyDbGraph.cpp:678 (binding side) vs AI/Data/classes_without_tests.json:1294-1297 (C++/SDK side)
  Evidence: `PyDb.EvalGraph` is listed in AI/Data/classes_without_tests.json:1294-1297 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. All other bindings in the chain at PyRxCore/PyDbGraph.cpp:678-696 match the `.pyi` slice at pyrx/PyDb.pyi:14963-14995, the declarations at PyRxCore/PyDbGraph.h:165-194, and the SDK `AcDbEvalGraph` declarations at M:\Dev\ArxSdk\ARX2027\inc\dbeval.h:661-1010 (constructors, `addNode`/`removeNode`/`evaluate`/`getAllNodes`/`getNode`, and the static `hasGraph`/`getGraph`/`createGraph`/`removeGraph` object overloads), with no other swapped arguments or wrong receivers found.
  Proposed fix: Add a dedicated CAD test for `EvalGraph` covering construction by id/mode, `addNode`/`removeNode`/`evaluate`/`getNode`/`hasNode`/`getAllNodes`, the static graph helpers, and `desc()`/`cast()`/`className()`.

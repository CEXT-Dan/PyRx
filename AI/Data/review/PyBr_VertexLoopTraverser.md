---
module: PyBr
class: VertexLoopTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:750
binding: PyRxCore/PyBrTraverser.cpp:1451
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrTraverser.cpp:1519 vs M:\Dev\ArxSdk\ARX2028\utils\brep\inc\brvltrav.h:96
  Evidence: `PyBrVertexLoopTraverser::className()` (bound at PyRxCore/PyBrTraverser.cpp:1458, declared at PyRxCore/PyBrTraverser.h:426) returns `"AcBrBrVertexLoopTraverser"` (duplicated `Br`), but the SDK class is `AcBrVertexLoopTraverser` (also used correctly by `desc()` at PyRxCore/PyBrTraverser.cpp:1514 and by the sibling `PyBrVertexEdgeTraverser::className()` at PyRxCore/PyBrTraverser.cpp:1435).
  Proposed fix: Change the returned string at PyRxCore/PyBrTraverser.cpp:1519 to `"AcBrVertexLoopTraverser"`.
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:1451 vs AI/Data/classes_without_tests.json:522
  Evidence: `VertexLoopTraverser` is listed in `classes_without_tests.json` (module `PyBr`, class `VertexLoopTraverser`) and was not found in `tested_classes.json`; the binding chain at PyRxCore/PyBrTraverser.cpp:1451–1460 has no test coverage context. This is context only, not a binding defect by itself.
  Proposed fix: Add CAD tests exercising `getVertex`/`getLoop`/`setVertex`/`setLoop`/`setVertexAndLoop` and `className()`/`desc()`.

---
module: PyBr
class: VertexEdgeTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:730
binding: PyRxCore/PyBrTraverser.cpp:1373
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:1373 (binding side) vs AI/Data/classes_without_tests.json:518-521 (C++/SDK side)
  Evidence: `VertexEdgeTraverser` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyBrTraverser.cpp:1374 matches the no-arg `__init__` at pyrx/PyBr.pyi:731; `getEdge`/`getVertex`/`setVertex`/`setEdge` at PyRxCore/PyBrTraverser.cpp:1375-1378 match pyrx/PyBr.pyi:745-748, the declarations at PyRxCore/PyBrTraverser.h:398-401, and the `DS.ARGS({ "val: ..." })` strings; the wrapper bodies at PyRxCore/PyBrTraverser.cpp:1404-1426 forward to the SDK `AcBrVertexEdgeTraverser` methods at M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brvetrav.h:98-101 and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrVertexEdgeTraverser.h:21-24, including `getEdge`/`getVertex` returning the filled local and `setVertex`/`setEdge` dereferencing `PyBrVertex::impObj()`/`PyBrEdge::impObj()`; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:1379-1380 match pyrx/PyBr.pyi:733-744 and the bodies at PyRxCore/PyBrTraverser.cpp:1428-1436.
  Proposed fix: Add a CAD test exercising `VertexEdgeTraverser()`, `getEdge()`/`getVertex()`, `setEdge()`/`setVertex()`, and static `className()`/`desc()`.

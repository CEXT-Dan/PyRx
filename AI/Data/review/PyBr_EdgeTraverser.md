---
module: PyBr
class: EdgeTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:177
binding: PyRxCore/PyBrTraverser.cpp:208
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:208 (binding side) vs AI/Data/classes_without_tests.json:426-429 (C++/SDK side)
  Evidence: `EdgeTraverser` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` plus `init<const PyBrBrep&>` at PyRxCore/PyBrTraverser.cpp:209-210 match the optional `val: PyBr.Brep = ...` `__init__` at pyrx/PyBr.pyi:178; `setBrepAndEdge`/`setBrep`/`setEdge`/`getBrep`/`getEdge`/`getEdges` at PyRxCore/PyBrTraverser.cpp:211-216 match pyrx/PyBr.pyi:192-197, the declarations at PyRxCore/PyBrTraverser.h:89-94, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:248-284 forwarding to the SDK `AcBrBrepEdgeTraverser` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrBrepEdgeTraverser.h:21-25; `getEdges` at PyRxCore/PyBrTraverser.cpp:277-284 correctly iterates `restart()`/`done()`/`next()` appending `getEdge()`; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:217-218 match pyrx/PyBr.pyi:180-191 and the bodies at PyRxCore/PyBrTraverser.cpp:286-294.
  Proposed fix: Add a CAD test exercising the constructors and `getBrep`/`getEdge`/`getEdges`/`setBrep`/`setBrepAndEdge`/`setEdge`.

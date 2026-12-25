---
module: PyBr
class: VertexTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:771
binding: PyRxCore/PyBrTraverser.cpp:511
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:511 (binding side) vs AI/Data/classes_without_tests.json:526-529 (C++/SDK side)
  Evidence: `VertexTraverser` is listed in `AI/Data/classes_without_tests.json:526-529` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` plus `init<const PyBrBrep&>` at PyRxCore/PyBrTraverser.cpp:512-513 match the optional `val: PyBr.Brep = ...` `__init__` at pyrx/PyBr.pyi:772 and the constructors at PyRxCore/PyBrTraverser.cpp:525-534 (the `PyBrBrep` constructor forwards to `setBrep(brep)`); `setBrep`/`setVertex`/`getBrep`/`getVertex`/`getVertexs`/`setBrepAndVertex` at PyRxCore/PyBrTraverser.cpp:514-519 match pyrx/PyBr.pyi:786-791, the declarations at PyRxCore/PyBrTraverser.h:164-169, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:551-587 forwarding to the SDK `AcBrBrepVertexTraverser` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrBrepVertexTraverser.h:21-25 (also ARX2028 `brbvtrav.h:106-110`); `getVertexs` at PyRxCore/PyBrTraverser.cpp:565-572 correctly iterates `restart()`/`done()`/`next()` appending `getVertex()`; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:520-521 match pyrx/PyBr.pyi:774-785 and the bodies at PyRxCore/PyBrTraverser.cpp:589-597, with `className()` returning the correct SDK name `AcBrBrepVertexTraverser` and `desc()` forwarding to `AcBrBrepVertexTraverser::desc()`.
  Proposed fix: Add a CAD test exercising the constructors and `getBrep`/`getVertex`/`getVertexs`/`setBrep`/`setBrepAndVertex`/`setVertex`, plus static `className()`/`desc()`.

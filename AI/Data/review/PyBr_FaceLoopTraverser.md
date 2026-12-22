---
module: PyBr
class: FaceLoopTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:350
binding: PyRxCore/PyBrTraverser.cpp:896
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:896 (binding side) vs AI/Data/classes_without_tests.json:450-453 (C++/SDK side)
  Evidence: `FaceLoopTraverser` is listed in AI/Data/classes_without_tests.json:450-453 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The bindings themselves match across layers: `init<>` at PyRxCore/PyBrTraverser.cpp:897 matches the no-arg `__init__` at pyrx/PyBr.pyi:351, with owning constructors delegating with `, true` at PyRxCore/PyBrTraverser.cpp:909-917; `getFace`/`getLoop` at PyRxCore/PyBrTraverser.cpp:898-899 match pyrx/PyBr.pyi:365-366, and `setFaceAndLoop`/`setFace`/`setLoop`/`setFaceTraverser` at PyRxCore/PyBrTraverser.cpp:900-903 match pyrx/PyBr.pyi:367-370, the declarations at PyRxCore/PyBrTraverser.h:261-266, and the `DS.ARGS({ "val: ..." })` strings. The wrapper bodies at PyRxCore/PyBrTraverser.cpp:929-961 forward to the SDK `AcBrFaceLoopTraverser` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrFaceLoopTraverser.h:22-29, including `setFaceTraverser` correctly resolving to `setFace(const AcBrShellFaceTraverser&)` at AcBrFaceLoopTraverser.h:26 via `PyBrShellFaceTraverser::impObj()` returning `AcBrShellFaceTraverser*` at PyRxCore/PyBrTraverser.h:382; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:904-905 return `"AcBrFaceLoopTraverser"` / `AcBrFaceLoopTraverser::desc()` at PyRxCore/PyBrTraverser.cpp:963-971.
  Proposed fix: Add a CAD test exercising `FaceLoopTraverser()`, `getFace()`/`getLoop()`, `setFace()`/`setFaceAndLoop()`/`setLoop()`/`setFaceTraverser()`, and static `className()`/`desc()`.

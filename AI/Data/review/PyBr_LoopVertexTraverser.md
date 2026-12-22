---
module: PyBr
class: LoopVertexTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:470
binding: PyRxCore/PyBrTraverser.cpp:1101
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrTraverser.cpp:1110 vs M:\Dev\ArxSdk\ARX2028\utils\brep\inc\brlvtrav.h:133
  Evidence: `.def("className", ...)` at PyRxCore/PyBrTraverser.cpp:1110 binds `PyBrLoopVertexTraverser::className()` at PyRxCore/PyBrTraverser.cpp:1181-1184, which returns `std::string{ "AcBrBrLoopVertexTraverser" }` (duplicated `Br`). The SDK class is `AcBrLoopVertexTraverser` at M:\Dev\ArxSdk\ARX2028\utils\brep\inc\brlvtrav.h:133, and `desc()` at PyRxCore/PyBrTraverser.cpp:1176-1179 correctly forwards to `AcBrLoopVertexTraverser::desc()`. The `.pyi` at pyrx/PyBr.pyi:474 only types the return as `str`, so the wrong name is not caught there.
  Proposed fix: Change the returned literal at PyRxCore/PyBrTraverser.cpp:1183 to `"AcBrLoopVertexTraverser"`.
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:1101 (binding side) vs AI/Data/classes_without_tests.json:470-473 (C++/SDK side)
  Evidence: `LoopVertexTraverser` is listed in AI/Data/classes_without_tests.json:470-473 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The remaining bindings match across layers: `init<>` at PyRxCore/PyBrTraverser.cpp:1102 matches the no-arg `__init__` at pyrx/PyBr.pyi:471; `getLoop`/`getVertex`/`getParamPoint`/`setLoopAndVertex`/`setLoopTraverser`/`setLoop`/`setVertex` at PyRxCore/PyBrTraverser.cpp:1103-1109 match pyrx/PyBr.pyi:485-491, the declarations at PyRxCore/PyBrTraverser.h:324-330, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:1135-1174 forwarding to the SDK `AcBrLoopVertexTraverser` methods at M:\Dev\ArxSdk\ARX2028\utils\brep\inc\brlvtrav.h:145-158 (including the two `setLoop` overloads, distinguished as `setLoopTraverser` for the `const AcBrFaceLoopTraverser&` overload).
  Proposed fix: Add a CAD test covering the constructor, `getLoop`/`getVertex`/`getParamPoint`, `setLoop`/`setLoopAndVertex`/`setLoopTraverser`/`setVertex`, and static `className()`/`desc()`.

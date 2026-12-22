---
module: PyBr
class: EdgeLoopTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:155
binding: PyRxCore/PyBrTraverser.cpp:702
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyBrTraverser.cpp:707, 754-761 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrEdgeLoopTraverser.h:27 (C++/SDK side)
  Evidence: pyi says `setVertexAndEdge(self, val: PyBr.VertexEdgeTraverser, /) -> None` unconditionally at pyrx/PyBr.pyi:175 and the `.def` chain binds `setVertexAndEdge` at PyRxCore/PyBrTraverser.cpp:707, but the body throws `PyNotimplementedByHost()` under `#if defined(_BRXTARGET270)` at PyRxCore/PyBrTraverser.cpp:756-757 (defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95) and only calls `impObj()->setEdge(*vertexEdge.impObj())` in the `#else` branch at PyRxCore/PyBrTraverser.cpp:759. The BRX V27 SDK declares `AcBr::ErrorStatus setEdge(const AcBrVertexEdgeTraverser&)` at AcBrEdgeLoopTraverser.h:27, matching ARX at M:\Dev\ArxSdk\ARX2028\utils\brep\inc\breltrav.h:137, so the advertised method is unreachable on `_BRXTARGET270` builds despite the SDK supporting it.
  Proposed fix: Remove the `_BRXTARGET270` guard from `PyBrEdgeLoopTraverser::setVertexAndEdge` at PyRxCore/PyBrTraverser.cpp:754-761 so it calls `impObj()->setEdge(*vertexEdge.impObj())` on all hosts, or document the build constraint that requires the guard.
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:702 (binding side) vs AI/Data/classes_without_tests.json:422-425 (C++/SDK side)
  Evidence: `EdgeLoopTraverser` is listed in AI/Data/classes_without_tests.json:422-425 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `getEdge`/`getLoop`, `setEdge`/`setLoop`, `setEdgeAndLoop`, and `setVertexAndEdge` (including `_BRXTARGET270` builds once the guard above is fixed).

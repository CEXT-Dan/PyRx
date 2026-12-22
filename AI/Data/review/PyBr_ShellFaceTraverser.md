---
module: PyBr
class: ShellFaceTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:632
binding: PyRxCore/PyBrTraverser.cpp:1283
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrTraverser.cpp:1291 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrShellFaceTraverser.h:13 (C++/SDK side)
  Evidence: `.def("className", &PyBrShellFaceTraverser::className, ...)` at PyRxCore/PyBrTraverser.cpp:1291 is backed by `PyBrShellFaceTraverser::className()` returning `"AcBrBrShellFaceTraverser"` (doubled `Br`) at PyRxCore/PyBrTraverser.cpp:1355-1358, while the SDK class is `AcBrShellFaceTraverser` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrShellFaceTraverser.h:13 and `desc()` correctly uses `AcBrShellFaceTraverser::desc()` at PyRxCore/PyBrTraverser.cpp:1350-1353.
  Proposed fix: Return `"AcBrShellFaceTraverser"` from `PyBrShellFaceTraverser::className()`.
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:1283 (binding side) vs AI/Data/classes_without_tests.json:502-505 (C++/SDK side)
  Evidence: `ShellFaceTraverser` is listed in AI/Data/classes_without_tests.json:502-505 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The other bindings match across layers: `init<>` at PyRxCore/PyBrTraverser.cpp:1284 matches the no-arg `__init__` at pyrx/PyBr.pyi:633; `getShell`/`getFace`/`setShellAndFace`/`setShellTraverser`/`setShell`/`setFace` at PyRxCore/PyBrTraverser.cpp:1285-1290 match pyrx/PyBr.pyi:647-652, the declarations at PyRxCore/PyBrTraverser.h:373-378, and the `DS.ARGS({ "val: ..." })` strings; the wrapper bodies at PyRxCore/PyBrTraverser.cpp:1316-1348 forward to the SDK `AcBrShellFaceTraverser` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrShellFaceTraverser.h:22-27, including `setShellTraverser` correctly resolving to `setShell(const AcBrComplexShellTraverser&)` at AcBrShellFaceTraverser.h:25 via `PyBrComplexShellTraverser::impObj()` returning `AcBrComplexShellTraverser*` at PyRxCore/PyBrTraverser.h:197.
  Proposed fix: Add a CAD test exercising `ShellFaceTraverser()`, `getShell()`/`getFace()`, `setShellAndFace()`/`setShellTraverser()`/`setShell()`/`setFace()`, and static `className()`/`desc()`.

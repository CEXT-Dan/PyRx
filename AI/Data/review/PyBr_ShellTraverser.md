---
module: PyBr
class: ShellTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:654
binding: PyRxCore/PyBrTraverser.cpp:410
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:410 (binding side) vs AI/Data/classes_without_tests.json:506-509 (C++/SDK side)
  Evidence: `ShellTraverser` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` plus `init<const PyBrBrep&>` at PyRxCore/PyBrTraverser.cpp:411-412 match the optional `val: PyBr.Brep = ...` `__init__` at pyrx/PyBr.pyi:655; `setBrep`/`setShell`/`getBrep`/`getShell`/`getShells`/`setBrepAndShell` at PyRxCore/PyBrTraverser.cpp:413-418 match pyrx/PyBr.pyi:669-674, the declarations at PyRxCore/PyBrTraverser.h:139-144, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:450-486 forwarding to the SDK `AcBrBrepShellTraverser` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrBrepShellTraverser.h:21-25; `getShells` at PyRxCore/PyBrTraverser.cpp:479-486 correctly iterates `restart()`/`done()`/`next()` appending `getShell()`; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:419-420 match pyrx/PyBr.pyi:657-668 and the bodies at PyRxCore/PyBrTraverser.cpp:488-496, with `className()` returning the correct SDK name `AcBrBrepShellTraverser`.
  Proposed fix: Add a CAD test exercising the constructors and `getBrep`/`getShell`/`getShells`/`setBrep`/`setBrepAndShell`/`setShell`.

---
module: PyBr
class: Element2dNodeTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:236
binding: PyRxCore/PyBrTraverser.cpp:796
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:796 (binding side) vs AI/Data/classes_without_tests.json:438-441 (C++/SDK side)
  Evidence: `PyBr.Element2dNodeTraverser` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:438-441 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyBrTraverser.cpp:797 matches the no-argument `__init__` at pyrx/PyBr.pyi:237 and the default constructor delegating to `new AcBrElement2dNodeTraverser()` at PyRxCore/PyBrTraverser.cpp:810-813 (SDK default constructor at M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brentrav.h:115); `setElementTraverser`/`setElement`/`getElement`/`setNode`/`getNode`/`getSurfaceNormal`/`getParamPoint` at PyRxCore/PyBrTraverser.cpp:798-804 match pyrx/PyBr.pyi:251-257 and the header declarations at PyRxCore/PyBrTraverser.h:236-242, with bodies at PyRxCore/PyBrTraverser.cpp:830-871 forwarding to the SDK `setElement`/`getElement`/`setNode`/`getNode`/`getSurfaceNormal`/`getParamPoint` at M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brentrav.h:123-132 (identically at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrElement2dNodeTraverser.h:25-31); `setElementTraverser` correctly resolves to the `setElement(const AcBrMesh2dElement2dTraverser&)` overload because `PyBrMesh2dElement2dTraverser::impObj()` returns `AcBrMesh2dElement2dTraverser*` at PyRxCore/PyBrTraverser.cpp:1270; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:805-806 match pyrx/PyBr.pyi:239-250 and return `"AcBrElement2dNodeTraverser"` / `AcBrElement2dNodeTraverser::desc()` at PyRxCore/PyBrTraverser.cpp:873-881.
  Proposed fix: Add a CAD test exercising `Element2dNodeTraverser()`, `setElementTraverser()`/`setElement()`/`getElement()`, `setNode()`/`getNode()`, `getSurfaceNormal()`, and `getParamPoint()`.

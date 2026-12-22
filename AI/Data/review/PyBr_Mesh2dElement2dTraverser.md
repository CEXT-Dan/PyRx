---
module: PyBr
class: Mesh2dElement2dTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:541
binding: PyRxCore/PyBrTraverser.cpp:1199
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:1199 (binding side) vs AI/Data/classes_without_tests.json:487-489 (C++/SDK side)
  Evidence: `PyBr.Mesh2dElement2dTraverser` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:487-489 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyBrTraverser.cpp:1200 matches the no-argument `__init__` at pyrx/PyBr.pyi:542 and the default constructor delegating to `new AcBrMesh2dElement2dTraverser()` at PyRxCore/PyBrTraverser.cpp:1211-1214 (SDK default constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrMesh2dElement2dTraverser.h:17); `getMesh`/`getElement`/`setMeshAndElement`/`setMesh`/`setElement` at PyRxCore/PyBrTraverser.cpp:1201-1205 match pyrx/PyBr.pyi:556-560 and the header declarations at PyRxCore/PyBrTraverser.h:349-353, with the `DS.ARGS({ "val: ..." })` names matching the `val` parameter in the `.pyi`, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:1231-1258 forwarding to the SDK `getMesh(AcBrMesh2d&) const`/`getElement(AcBrElement2d&) const`/`setMesh(const AcBrMesh2d&)`/`setElement(const AcBrElement2d&)`/`setMeshAndElement(const AcBrElement2d&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrMesh2dElement2dTraverser.h:21-25 (identically at M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brmetrav.h:94-98); `className`/`desc` at PyRxCore/PyBrTraverser.cpp:1206-1207 match pyrx/PyBr.pyi:544-555 and return `"AcBrMesh2dElement2dTraverser"` / `AcBrMesh2dElement2dTraverser::desc()` at PyRxCore/PyBrTraverser.cpp:1260-1268; `__reduce__` at pyrx/PyBr.pyi:543 is inherited and not shadowed by this class's own chain.
  Proposed fix: Add a CAD test exercising `Mesh2dElement2dTraverser()`, `getMesh()`/`setMesh()`, `getElement()`/`setElement()`, `setMeshAndElement()`, and static `className()`/`desc()`.

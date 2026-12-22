---
module: PyBr
class: Mesh
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:505
binding: PyRxCore/PyBrEntity.cpp:1063
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:1063 (binding side) vs AI/Data/classes_without_tests.json:478-481 (C++/SDK side)
  Evidence: `Mesh` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyBrEntity.cpp:1063 matches the non-instantiable `__init__` at pyrx/PyBr.pyi:506-510 and the pointer-only constructors at PyRxCore/PyBrEntity.h:297-298; `className` at PyRxCore/PyBrEntity.cpp:1064 matches the `@staticmethod` at pyrx/PyBr.pyi:512-513 and returns `"AcBrMesh"` at PyRxCore/PyBrEntity.cpp:1084-1087; `desc` at PyRxCore/PyBrEntity.cpp:1065 matches the `@staticmethod` at pyrx/PyBr.pyi:514-522 and delegates to `AcBrMesh::desc()` at PyRxCore/PyBrEntity.cpp:1079-1082. The SDK `AcBrMesh : public AcBrMeshEntity` at M:\Dev\ArxSdk\ARX2027\utils\brep\inc\brmesh.h:38 exposes no member functions beyond `ACRX_DECLARE_MEMBERS` at M:\Dev\ArxSdk\ARX2027\utils\brep\inc\brmesh.h:41 (providing `desc()` and `className()` at M:\Dev\ArxSdk\ARX2027\inc\rxboiler.h:89 and M:\Dev\ArxSdk\ARX2027\inc\rxboiler.h:95), and its constructor is protected at M:\Dev\ArxSdk\ARX2027\utils\brep\inc\brmesh.h:45, so there are no missing or extra bindings in this class's own chain.
  Proposed fix: Add a CAD test exercising `Mesh.className()` and `Mesh.desc()`, and an `isinstance` check on a derived `Mesh2d` instance (direct `Mesh()` construction is `no_init` by design).

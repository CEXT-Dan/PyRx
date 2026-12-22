---
module: PyBr
class: Mesh2d
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:525
binding: PyRxCore/PyBrEntity.cpp:1102
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrEntity.cpp:1102-1106 (binding side) vs M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brmesh2d.h:163 (C++/SDK side)
  Evidence: The `class_<PyBrMesh2d>` chain at PyRxCore/PyBrEntity.cpp:1102-1106, the wrapper declaration at PyRxCore/PyBrEntity.h:310-322, and the `.pyi` slice at pyrx/PyBr.pyi:525-539 bind only `init<>`, `className`, and `desc`; there is no `generate`. The SDK declares `AcBr::ErrorStatus generate(const AcBrMesh2dFilter& meshFilter)` at M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brmesh2d.h:163 (identical at M:\Dev\ArxSdk\ARX2027\utils\brep\inc\brmesh2d.h:163), described as the mesh-generation entry point at brmesh2d.h:46-64, and no `AcBrMesh2dFilter`/`generate` binding exists elsewhere in `PyRxCore/` or `pyrx/`. The SDK `set`/`get` at brmesh2d.h:159-160 are not flagged: they operate on the unexported internal `AcBrMesh2dData` type and are documented as internal use only at brmesh2d.h:40-44. The bound members otherwise match: `init<>` at PyRxCore/PyBrEntity.cpp:1103 matches `__init__` at pyrx/PyBr.pyi:526 and the default constructor forwarding to `new AcBrMesh2d()` at PyRxCore/PyBrEntity.cpp:1109-1112 (SDK default constructor at brmesh2d.h:151); `className`/`desc` at PyRxCore/PyBrEntity.cpp:1104-1105 match pyrx/PyBr.pyi:528-539 and return `"AcBrMesh2d"` / `AcBrMesh2d::desc()` at PyRxCore/PyBrEntity.cpp:1129-1137; `bases<PyBrMesh>` at PyRxCore/PyBrEntity.cpp:1102 matches `class Mesh2d(PyBr.Mesh)` at pyrx/PyBr.pyi:525.
  Proposed fix: Add a `PyBrMesh2dFilter` wrapper (with `insert`/`make_pair` over `AcBrEntity` + `AcBrMesh2dControl`) and a `PyBrMesh2d::generate` wrapper forwarding to `impObj()->generate(...)` (throwing via `PyThrowBadBr`), bind it in `makePyBrMesh2dWrapper`, and regenerate the `.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:1102 (binding side) vs AI/Data/classes_without_tests.json:482-485 (C++/SDK side)
  Evidence: `Mesh2d` is listed in `AI/Data/classes_without_tests.json:482-485` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `Mesh2d()`, `className()`, and `desc()`, and `generate()` once bound.

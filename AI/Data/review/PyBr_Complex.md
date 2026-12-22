---
module: PyBr
class: Complex
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:74
binding: PyRxCore/PyBrEntity.cpp:445
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:445 (binding side) vs AI/Data/classes_without_tests.json:406-409 (C++/SDK side)
  Evidence: `Complex` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyBrEntity.cpp:446 matches `__init__(self, /)` at pyrx/PyBr.pyi:75, `className` at PyRxCore/PyBrEntity.cpp:447 matches the `@staticmethod` at pyrx/PyBr.pyi:77-78 and returns `"AcBrComplex"` at PyRxCore/PyBrEntity.cpp:477-480, and `desc` at PyRxCore/PyBrEntity.cpp:448 matches the `@staticmethod` at pyrx/PyBr.pyi:79-80 and delegates to `AcBrComplex::desc()` at PyRxCore/PyBrEntity.cpp:472-475. The wrapper declarations at PyRxCore/PyBrEntity.h:109-120 and bodies at PyRxCore/PyBrEntity.cpp:452-488 use only the default/copy/pointer constructors, which correspond to the SDK `AcBrComplex` constructors at M:\Dev\ArxSdk\BRXSDK_PYRX_V26_1_05\utils\brep\inc\AcBr\AcBrComplex.h:14-15 (also M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brcplx.h:45-46); the SDK class exposes no other member functions beyond `ACRX_DECLARE_MEMBERS`, so there are no missing or extra bindings in this class's own chain.
  Proposed fix: Add a CAD test exercising `Complex()`, `Complex.className()`, and `Complex.desc()`.

---
module: PyBr
class: Element
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:199
binding: PyRxCore/PyBrEntity.cpp:965
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:965 (binding side) vs AI/Data/classes_without_tests.json:430-433 (C++/SDK side)
  Evidence: `Element` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyBrEntity.cpp:965 matches the non-instantiable `__init__` at pyrx/PyBr.pyi:200-204, `className` at PyRxCore/PyBrEntity.cpp:966 matches the `@staticmethod` at pyrx/PyBr.pyi:206-207 and returns `"AcBrElement"` at PyRxCore/PyBrEntity.cpp:986-989, and `desc` at PyRxCore/PyBrEntity.cpp:967 matches the `@staticmethod` at pyrx/PyBr.pyi:208-217 and delegates to `AcBrElement::desc()` at PyRxCore/PyBrEntity.cpp:981-984. The wrapper declarations at PyRxCore/PyBrEntity.h:259-269 and bodies at PyRxCore/PyBrEntity.cpp:971-997 use only pointer constructors delegating to `PyBrMeshEntity`, matching the SDK `AcBrElement : public AcBrMeshEntity` at M:\Dev\ArxSdk\BRXSDK_PYRX_V26_1_05\utils\brep\inc\AcBr\AcBrElement.h:9; the SDK class exposes no member functions beyond `ACRX_DECLARE_MEMBERS` at M:\Dev\ArxSdk\BRXSDK_PYRX_V26_1_05\utils\brep\inc\AcBr\AcBrElement.h:12, so there are no missing or extra bindings in this class's own chain.
  Proposed fix: Add a CAD test exercising `Element.className()` and `Element.desc()`, and an `isinstance` check on a derived `Element2d` instance (direct `Element()` construction is `no_init` by design).

---
module: PyBrxBim
class: BimMaterial
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:496
binding: PyRxCore/PyBrxBimObject.cpp:1540
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxBimObject.cpp:1540-1545 (binding chain) vs PyRxCore/PyBrxBimObject.h:344-347 and PyRxCore/PyBrxBimObject.cpp:1573-1591 (wrapper bodies) and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:884-887 (SDK)
  Evidence: the `class_<PyBrxBimMaterial, bases<PyBrxBimObject>>` chain binds only the two constructors, `cast`, and `className`; it has no `.def` for `comments()`, `appearance()`, `cutPattern()`, or `surfacePattern()`. The wrapper class declares all four (PyRxCore/PyBrxBimObject.h:344-347) and the bodies correctly delegate to `impObj()->comments()` / `appearance()` / `cutPattern()` / `surfacePattern()` (PyRxCore/PyBrxBimObject.cpp:1573-1591), matching the SDK `BrxBimMaterial` accessors at BuildingElements.h:884-887. The `.pyi` (pyrx/PyBrxBim.pyi:496-507) likewise omits all four.
  Proposed fix: add `.def("comments", &PyBrxBimMaterial::comments, DS.ARGS())`, `.def("appearance", &PyBrxBimMaterial::appearance, DS.ARGS())`, `.def("cutPattern", &PyBrxBimMaterial::cutPattern, DS.ARGS())`, and `.def("surfacePattern", &PyBrxBimMaterial::surfacePattern, DS.ARGS())` to the chain; the `.pyi` will regenerate from the binding.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:612 (BimMaterial listed as untested) vs PyRxCore/PyBrxBimObject.cpp:1540 (binding chain)
  Evidence: `BimMaterial` appears in `classes_without_tests.json`; no CAD test covers this class, including the unbound accessors above.
  Proposed fix: add a CAD test exercising `BimMaterial()` / `BimMaterial(name)` and the newly bound accessors.

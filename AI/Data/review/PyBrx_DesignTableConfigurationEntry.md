---
module: PyBrx
class: DesignTableConfigurationEntry
verdict: FINDINGS
pyi: pyrx/PyBrx.pyi:290
binding: PyRxCore/PyBrxConstraints3d.cpp:588
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxConstraints3d.cpp:588 (binding side) vs AI/Data/classes_without_tests.json:562-565 (C++/SDK side)
  Evidence: `DesignTableConfigurationEntry` is listed in `AI/Data/classes_without_tests.json:562-565` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyBrxConstraints3d.cpp:588 matches the raising `__init__` at pyrx/PyBrx.pyi:291-295; the four no-argument `.def` bindings at PyRxCore/PyBrxConstraints3d.cpp:589-592 (`variableName`, `value`, `isDoubleValue`, `valueAsDouble`) match the declarations at pyrx/PyBrx.pyi:299-301, the wrapper declarations at PyRxCore/PyBrxConstraints3d.h:158-161, and the SDK `AcDesignTableConfigurationEntry` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\AcConstraints3d.h:516-526 (all taking an output parameter and returning `Acad::ErrorStatus`); the wrapper bodies at PyRxCore/PyBrxConstraints3d.cpp:602-628 call the correct `impObj()` member with the correct output type (`AcString`, `AcString`, `bool`, `double`) and return `wstr_to_utf8(val)` / `val` with the correct type. Static `className` at PyRxCore/PyBrxConstraints3d.cpp:593, `PyRxCore/PyBrxConstraints3d.h:162`, and `PyRxCore/PyBrxConstraints3d.cpp:630-633` matches `@staticmethod def className() -> str` at pyrx/PyBrx.pyi:297-298 and returns `"AcDesignTableConfigurationEntry"`. `DS.ARGS()` with no argument names at PyRxCore/PyBrxConstraints3d.cpp:589-592 is appropriate for these parameterless methods (PyDocString.h:8).
  Proposed fix: Add a CAD test exercising `DesignTableConfigurationEntry` obtained via `DesignTableConfiguration.variables()`, including `variableName()`, `value()`, `isDoubleValue()`, `valueAsDouble()`, and static `className()`.

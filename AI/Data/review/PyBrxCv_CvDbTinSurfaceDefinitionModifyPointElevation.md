---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionModifyPointElevation
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3158
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1024
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1032 (binding side) vs PyRxCore/PyBrxCvDbTinSurfaceDef.h:349 (C++/SDK side)
  Evidence: `.def("setIsDeltaElevation", ..., DS.ARGS({ "val : float" }))` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1032 and `def setIsDeltaElevation(self, val: float, /) -> bool` at pyrx/PyBrxCv.pyi:3183 both declare `float`, but the wrapper declares `bool setIsDeltaElevation(const bool isDeltaElevation) const` at PyRxCore/PyBrxCvDbTinSurfaceDef.h:349, forwards a `bool` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1079-1082, and the SDK declares `bool setIsDeltaElevation(const bool isDeltaElevation)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:383. The wrapper body itself is correct; the doc-string type and the generated `.pyi` contradict it.
  Proposed fix: Change the `DS.ARGS` entry at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1032 to `{ "val : bool" }` and regenerate `pyrx/PyBrxCv.pyi:3183` so `val` is `bool`.
- [WARNING] OVERLOAD — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1026 (binding side) vs pyrx/PyBrxCv.pyi:3159 (C++/SDK side)
  Evidence: The binding registers two constructors, `init<>()` and `init<const AcGePoint2d&, double, bool>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1025-1026, matching the wrapper constructors at PyRxCore/PyBrxCvDbTinSurfaceDef.h:340-341 and the SDK constructors at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:367-368; the 3-argument wrapper forwards `pt, elevation, isDeltaElevation` in SDK order at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1044-1047. The `.pyi` declares only `def __init__(self, /) -> None` at pyrx/PyBrxCv.pyi:3159, omitting the 3-argument overload.
  Proposed fix: Add an `@overload` `__init__(self, pt: PyGe.Point2d, elevation: float, isDeltaElevation: bool, /) -> None` alongside the existing no-argument `__init__` at pyrx/PyBrxCv.pyi:3159 (regenerate the `.pyi` from the binary after fixing the `DS.ARGS` drift above).
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1024 (binding side) vs AI/Data/classes_without_tests.json:1010-1013 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbTinSurfaceDefinitionModifyPointElevation` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1010-1013 and has no entry in `tested_classes.json`; context only, not a defect by itself. The remaining bindings (`position`, `setPosition`, `elevation`, `setElevation`, `isDeltaElevation`, `className`, `desc`, `cast`) match their wrapper bodies at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1054-1097 and the SDK declarations at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:374-383.
  Proposed fix: Add a CAD test exercising both `__init__` overloads and `position`/`setPosition`, `elevation`/`setElevation`, `isDeltaElevation`/`setIsDeltaElevation`.

---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionModifyPointsElevations
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3213
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1199
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxCv.pyi:3216 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1236
  Evidence: pyi says `addPointElevation(self, /) -> bool` with no parameters; .def at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1203 binds the C++ wrapper at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1236, declared at PyRxCore/PyBrxCvDbTinSurfaceDef.h:396, as `addPointElevation(const AcGePoint2d& position, double elevation) const`, forwarding both arguments in order to the SDK `addPointElevation(const AcGePoint2d& position, const double elevation)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:427.
  Proposed fix: Change the .pyi to `def addPointElevation(self, position: PyGe.Point2d, elevation: float, /) -> bool: ...`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxCv.pyi:3235 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1227
  Evidence: pyi says `pointElevationAt(self, /) -> tuple[bool, PyGe.Point2d]` with no parameters and a 2-tuple return; .def at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1202 binds the C++ wrapper at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1227, declared at PyRxCore/PyBrxCvDbTinSurfaceDef.h:395, as `pointElevationAt(const Adesk::UInt32 index) const`, returning `make_tuple(flag, position, elevation)` (3-tuple), forwarding to the SDK `pointElevationAt(const Adesk::UInt32 index, AcGePoint2d& position, double& elevation) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:426.
  Proposed fix: Change the .pyi to `def pointElevationAt(self, index: int, /) -> tuple[bool, PyGe.Point2d, float]: ...`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxCv.pyi:3238 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1241
  Evidence: pyi says `removePointElevationAt(self, /) -> bool` with no parameters; .def at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1204 binds the C++ wrapper at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1241, declared at PyRxCore/PyBrxCvDbTinSurfaceDef.h:397, as `removePointElevationAt(const Adesk::UInt32 index) const`, forwarding `index` to the SDK `removePointElevationAt(const Adesk::UInt32 index)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:429.
  Proposed fix: Change the .pyi to `def removePointElevationAt(self, index: int, /) -> bool: ...`.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1199 vs AI/Data/classes_without_tests.json:1020
  Evidence: The class has a binding chain at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1199 but is listed in AI/Data/classes_without_tests.json:1020 as having no test. Context only; not a binding defect by itself.
  Proposed fix: Add a CAD test exercising `pointElevationsCount`, `pointElevationAt`, `addPointElevation`, `removePointElevationAt`, and `removeAllPointElevations` once the .pyi signatures are corrected.

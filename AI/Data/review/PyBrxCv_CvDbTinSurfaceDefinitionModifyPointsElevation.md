---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionModifyPointsElevation
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3186
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1112
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1112 vs PyRxCore/PyBrxCvDbTinSurfaceDef.h:374
  Evidence: the `class_<...>` chain at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1112-1123 binds `positions`, `setPositions`, `elevation`, `setElevation`, and `isDeltaElevation` but no `setIsDeltaElevation`, and pyrx/PyBrxCv.pyi:3208 likewise omits it; yet the wrapper declares `bool setIsDeltaElevation(bool isDeltaElevation) const` at PyRxCore/PyBrxCvDbTinSurfaceDef.h:374, implements it at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1166-1169 forwarding to `impObj()->setIsDeltaElevation(isDeltaElevation)`, and the SDK declares `bool setIsDeltaElevation(const bool isDeltaElevation)` at M:\Dev\ArxSdk\BRXSDKV25_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:409.
  Proposed fix: add `.def("setIsDeltaElevation", &PyBrxCvDbTinSurfaceDefinitionModifyPointsElevation::setIsDeltaElevation, DS.ARGS({ "val : bool" }))` to the chain and regenerate/add the corresponding `setIsDeltaElevation` stub in the `.pyi`.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyBrxCv.pyi:3187 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1114
  Evidence: the `.def` chain binds a second constructor `init<const boost::python::list&, double, bool>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1114, implemented at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1131-1134 forwarding `(PyListToPoint2dArray(pos), elevation, isDeltaElevation)` to the SDK constructor `BrxCvDbTinSurfaceDefinitionModifyPointsElevation(const AcGePoint2dArray& positions, const double elevation, const bool isDeltaElevation)` at M:\Dev\ArxSdk\BRXSDKV25_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:394; pyrx/PyBrxCv.pyi:3187 declares only `def __init__(self, /) -> None: ...` with no `@overload` for `(positions: list[PyGe.Point2d], elevation: float, isDeltaElevation: bool)`.
  Proposed fix: add the missing `@overload` `__init__` signature to pyrx/PyBrxCv.pyi (or regenerate the stub from the binary).
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:1016 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1112
  Evidence: the class is listed in `AI/Data/classes_without_tests.json` (and `classes_without_tests.md:282`), so no CAD test covers the bindings reviewed at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1112-1123. This is context only, not a defect by itself.
  Proposed fix: add a CAD test exercising the bound methods and the 3-argument constructor once the findings above are addressed.

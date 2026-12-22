---
module: PyGe
class: Surface
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4512
binding: PyRxCore/PyGeSurface.cpp:24
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:4530-4541 (binding side) vs PyRxCore/PyGeSurface.h:44-45 (C++/SDK side)
  Evidence: pyi says `evalPoint(self, param: PyGe.Point3d, derivOrd: int, vecs: list[PyGe.Vector3d], /)` at pyrx/PyGe.pyi:4530-4532 and `evalPoint(self, param: PyGe.Point3d, derivOrd: int, vecs: list[PyGe.Vector3d], normal: PyGe.Vector3d, /)` at pyrx/PyGe.pyi:4534-4541, while the wrappers take `const AcGePoint2d& param` at PyRxCore/PyGeSurface.h:44-45 (bound at PyRxCore/PyGeSurface.cpp:42-43) and the SDK declares `evalPoint(const AcGePoint2d&, int, AcGeVector3dArray&)` and `evalPoint(const AcGePoint2d&, int, AcGeVector3dArray&, AcGeVector3d&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSurface.h:21-22. The first overload correctly uses `PyGe.Point2d` at pyrx/PyGe.pyi:4528 and the `DS.OVRL` doc string also says `Point2d` at PyRxCore/PyGeSurface.cpp:18-21, so the two `Point3d` overloads contradict both the `.def` chain and the doc string.
  Proposed fix: Change `param: PyGe.Point3d` to `param: PyGe.Point2d` in both pyi overloads at pyrx/PyGe.pyi:4530-4541.
- [WARNING] MISSING_BINDING — PyRxCore/PyGeSurface.cpp:24-47 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSurface.h:30 (C++/SDK side)
  Evidence: The `class_<PyGeSurface>` chain at PyRxCore/PyGeSurface.cpp:24-47 has no `.def("getClosestPointTo", ...)` and pyrx/PyGe.pyi:4512-4560 has no `getClosestPointTo`, although wrappers `getClosestPointTo1(const AcGePoint3d&)` and `getClosestPointTo2(const AcGePoint3d&, const AcGeTol&)` returning `PyGePointOnSurface` are declared at PyRxCore/PyGeSurface.h:32-33, implemented at PyRxCore/PyGeSurface.cpp:121-133, and forward to the SDK `void getClosestPointTo(const AcGePoint3d&, AcGePointOnSurface&, const AcGeTol& = AcGeContext::gTol) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSurface.h:30.
  Proposed fix: Add `.def("getClosestPointTo", &PyGeSurface::getClosestPointTo1)` and `.def("getClosestPointTo", &PyGeSurface::getClosestPointTo2, DS.ARGS({ "pt: PyGe.Point3d", "tol: PyGe.Tol = ..." }))` to the chain at PyRxCore/PyGeSurface.cpp:24-47 and add the matching `-> PointOnSurface` overloads to pyrx/PyGe.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyGeSurface.cpp:24-47 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSurface.h:31 (C++/SDK side)
  Evidence: The `class_<PyGeSurface>` chain at PyRxCore/PyGeSurface.cpp:24-47 has no `.def("getEnvelope", ...)` and pyrx/PyGe.pyi:4512-4560 has no `getEnvelope`, although `void getEnvelope(PyGeInterval&, PyGeInterval&) const` is declared at PyRxCore/PyGeSurface.h:38, implemented at PyRxCore/PyGeSurface.cpp:155-158, and forwards to the SDK `void getEnvelope(AcGeInterval&, AcGeInterval&) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSurface.h:31.
  Proposed fix: Add `.def("getEnvelope", &PyGeSurface::getEnvelope, DS.ARGS({ "intrvlX: PyGe.Interval", "intrvlY: PyGe.Interval" }))` to the chain at PyRxCore/PyGeSurface.cpp:24-47 and add the matching pyi signature (intervals mutated in place).
- [INFO] TEST_GAP — PyRxCore/PyGeSurface.cpp:24 (binding side) vs AI/Data/classes_without_tests.json:2102-2105 (C++/SDK side)
  Evidence: `PyGe.Surface` is listed in `AI/Data/classes_without_tests.json:2102-2105`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `paramOf`, `closestPointTo`, `evalPoint` (all three overloads), `isOn` (all four overloads), `distanceTo`, `isClosedInU`/`isClosedInV`, `isNormalReversed`/`reverseNormal`, `getClosestPointTo` and `getEnvelope` (once bound), `cast`/`copycast`, and `className`.

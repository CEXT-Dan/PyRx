---
module: PyBrxCv
class: CvTinTriangle
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3967
binding: PyRxCore/PyBrxCv.cpp:201
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyBrxCv.cpp:214 (binding side) vs pyrx/PyBrxCv.pyi:3973 (C++/SDK side)
  Evidence: The `.def` registers the method under the name `"intersectWith "` with a trailing space at PyRxCore/PyBrxCv.cpp:214, so the runtime attribute is `intersectWith ` (with space) and the documented `CvTinTriangle.intersectWith(linearEnt3d)` at pyrx/PyBrxCv.pyi:3973 does not exist. The wrapper body itself is otherwise correct: `BrxCvTinTriangleIntersectWith` at PyRxCore/PyBrxCv.cpp:181-195 takes the `PyGeLinearEnt3d` and returns `boost::python::make_tuple(bool, AcGePoint3d)`, matching the pyi `tuple` return and the `DS.ARGS({ "linearEnt3d:PyGe.LinearEnt3d" })` at PyRxCore/PyBrxCv.cpp:214.
  Proposed fix: Remove the trailing space: change `.def("intersectWith ", ...)` to `.def("intersectWith", ...)` at PyRxCore/PyBrxCv.cpp:214.
- [INFO] TEST_GAP — PyRxCore/PyBrxCv.cpp:201 (binding side) vs AI/Data/classes_without_tests.json:1122-1125 (C++/SDK side)
  Evidence: `CvTinTriangle` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. Apart from the trailing-space finding above, the chain at PyRxCore/PyBrxCv.cpp:201-216 matches pyrx/PyBrxCv.pyi:3967-3982 (the `__reduce__` at pyrx/PyBrxCv.pyi:3969 is the generated stub entry, not a separate `.def`): `init<>` and the direct `pointAt`/`locationAt`/`isVisible`/`isValid`/`neighborAt` bindings match the SDK `BrxCvTinTriangle` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:176-197, and the local helpers at PyRxCore/PyBrxCv.cpp:33-196 (`normal`, `plane`, `slope`, `aspect`, `centroid`, `circumcenter`, `isPointInside`, `intersectWith`) compute from `locationAt(0..2)` / `AcGeLinearEnt3d::intersectWith(const AcGePlanarEnt&, AcGePoint3d&, ...)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeLinearEnt3d.h:20 with no swapped arguments or wrong receivers found.
  Proposed fix: Add a CAD test exercising `intersectWith` under its documented name (after the fix), plus `normal`/`plane`/`slope`/`aspect`/`centroid`/`circumcenter`/`isPointInside` on a known triangle.

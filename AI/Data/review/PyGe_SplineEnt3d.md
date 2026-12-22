---
module: PyGe
class: SplineEnt3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4441
binding: PyRxCore/PyGeSplineEnt3d.cpp:13
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyGeSplineEnt3d.cpp:76-92 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSplineEnt3d.h:29 (C++/SDK side)
  Evidence: pyi says `continuityAtKnot(self, idx: int, tol: PyGe.Tol = ..., /) -> int` at pyrx/PyGe.pyi:4452 and the `.def` chain binds `continuityAtKnot1`/`continuityAtKnot2` at PyRxCore/PyGeSplineEnt3d.cpp:20-21, but both bodies throw `PyNotimplementedByHost()` under `#if defined(_BRXTARGET270)` at PyRxCore/PyGeSplineEnt3d.cpp:78-79 and :87-88. The BRX V27 SDK declares `int continuityAtKnot(int, const AcGeTol& = AcGeContext::gTol) const` at AcGeSplineEnt3d.h:29, matching ARX at M:\Dev\ArxSdk\ARX2027\inc\gesent3d.h:43-44, so the advertised method is unreachable on `_BRXTARGET270` builds.
  Proposed fix: Remove the `_BRXTARGET270` guards from `continuityAtKnot1`/`continuityAtKnot2` at PyRxCore/PyGeSplineEnt3d.cpp:76-92 so both call `impObj()->continuityAtKnot(...)` on all hosts.
- [WARNING] WRAPPER_BODY — PyRxCore/PyGeSplineEnt3d.cpp:124-131 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSplineEnt3d.h:22 (C++/SDK side)
  Evidence: pyi says `setKnotAt(self, idx: int, val: float, /) -> None` at pyrx/PyGe.pyi:4467 and the `.def` binds `PyGeSplineEnt3d::setKnotAt` at PyRxCore/PyGeSplineEnt3d.cpp:28, but the body throws `PyNotimplementedByHost()` under `#if defined(_BRXTARGET270)` at PyRxCore/PyGeSplineEnt3d.cpp:126-127. The BRX V27 SDK declares `AcGeSplineEnt3d& setKnotAt(int, double)` at AcGeSplineEnt3d.h:22, matching ARX at M:\Dev\ArxSdk\ARX2027\inc\gesent3d.h:58, and the analogous `setControlPointAt` at PyRxCore/PyGeSplineEnt3d.cpp:138-141 is unguarded.
  Proposed fix: Remove the `_BRXTARGET270` guard from `setKnotAt` at PyRxCore/PyGeSplineEnt3d.cpp:124-131 so it calls `impObj()->setKnotAt(idx, val)` on all hosts.
- [INFO] TEST_GAP — PyRxCore/PyGeSplineEnt3d.cpp:13 (binding side) vs AI/Data/classes_without_tests.json:2094-2097 (C++/SDK side)
  Evidence: `SplineEnt3d` is listed in AI/Data/classes_without_tests.json:2094-2097 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the accessors, `continuityAtKnot` overloads, `setKnotAt`/`setControlPointAt`, and `cast`/`copycast`/`className`, including `_BRXTARGET270` builds once the guards above are fixed.

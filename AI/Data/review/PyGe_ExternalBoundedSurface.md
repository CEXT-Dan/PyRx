---
module: PyGe
class: ExternalBoundedSurface
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2274
binding: PyRxCore/PyGeSurface.cpp:670
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSurface.cpp:793-796 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeExternalBoundedSurface.h:32 (C++/SDK side)
  Evidence: pyi says `getContours(self, /) -> tuple` at pyrx/PyGe.pyi:2303 and the binding binds `&PyGeExternalBoundedSurface::getContours` at PyRxCore/PyGeSurface.cpp:685 (declared `boost::python::tuple getContours() const` at PyRxCore/PyGeSurface.h:198), but the body at PyRxCore/PyGeSurface.cpp:793-796 unconditionally `throw PyNotimplementedByHost()` and never calls the SDK `void getContours(int&, AcGeCurveBoundary*&) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeExternalBoundedSurface.h:32 (declared identically in the checked BRXSDK_PYRX_V24/V25/V26 headers). Unlike `getBaseExternalSurface` (PyRxCore/PyGeSurface.cpp:779-785), this stub has no `_BRXTARGET270` guard, so the advertised `tuple` return is unreachable on every target.
  Proposed fix: Implement `getContours()` by calling `impObj()->getContours(count, boundaries)` and building the returned tuple from the `AcGeCurveBoundary` array (this requires a `CurveBoundary` Python representation, which does not currently exist in `PyRxCore`), instead of throwing unconditionally.
- [INFO] TEST_GAP — PyRxCore/PyGeSurface.cpp:670 (binding side) vs AI/Data/classes_without_tests.json:1970-1973 (C++/SDK side)
  Evidence: `ExternalBoundedSurface` is listed in `AI/Data/classes_without_tests.json:1970-1973` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `externalSurfaceKind`, `isDefined`, `getExternalSurface`, the `is*` predicates, `getBaseSurface`, `getBaseExternalSurface`, `numContours`, `getContours` (once implemented), `cast`/`copycast`, and `className`.

---
module: PyGe
class: OffsetSurface
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3407
binding: PyRxCore/PyGeSurface.cpp:1008
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGeSurface.cpp:1008-1013 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\geoffsf.h:39-66 (C++/SDK side)
  Evidence: The `class_<PyGeOffsetSurface, bases<PyGeSurface>>` chain binds only `init<>`, `cast`, `copycast`, and `className`, and the wrapper declaration at PyRxCore/PyGeSurface.h:264-277 declares no other Python-facing methods; `pyrx/PyGe.pyi:3407-3418` likewise exposes only the no-arg `__init__`, `cast`, `copycast`, and `className`. The SDK `AcGeOffsetSurface` declares a further constructor `AcGeOffsetSurface(AcGeSurface* baseSurface, double offsetDist, Adesk::Boolean makeCopy = Adesk::kTrue)` (geoffsf.h:39-41), `isPlane`/`isBoundedPlane`/`isSphere`/`isCylinder`/`isCone`/`isTorus` (geoffsf.h:46-51), `getSurface(AcGeSurface*&) const` (geoffsf.h:55), `getConstructionSurface(AcGeSurface*& base) const` (geoffsf.h:59), `offsetDist() const` (geoffsf.h:61), and `set(AcGeSurface*, double offsetDist, Adesk::Boolean makeCopy = Adesk::kTrue)` (geoffsf.h:65-66). The bound `init<>`/`cast`/`copycast`/`className` bodies at PyRxCore/PyGeSurface.cpp:1018-1059 are themselves correct against the SDK default constructor (geoffsf.h:38), `PyGeEntity3d::copy()` (M:\Dev\ArxSdk\ARX2027\inc\geent3d.h:40), and the header declarations.
  Proposed fix: Add `PyGeOffsetSurface` wrappers forwarding to `impObj()` for the `(baseSurface, offsetDist, makeCopy)` constructor, `set`, the six `is*` predicates, `getSurface`, `getConstructionSurface`, and `offsetDist` (returning `PyGeSurface` for the `AcGeSurface*&` out-params, following `PyGeExternalBoundedSurface::getBaseSurface` at PyRxCore/PyGeSurface.cpp:768-774), bind them in the chain at PyRxCore/PyGeSurface.cpp:1008-1013, and regenerate the `.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyGeSurface.cpp:1008 (binding side) vs AI/Data/classes_without_tests.json:2026-2029 (C++/SDK side)
  Evidence: `OffsetSurface` is listed in `AI/Data/classes_without_tests.json:2026-2029` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the no-arg constructor, `cast`/`copycast` independence, and `className`, plus the newly bound SDK methods once implemented.

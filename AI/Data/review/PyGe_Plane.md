---
module: PyGe
class: Plane
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3456
binding: PyRxCore/PyGePlane.cpp:51
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePlane.cpp:116-119 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc\geplane.h:46 (C++/SDK side)
  Evidence: pyi says `signedDistanceTo(self, pt: PyGe.Point3d, /) -> float` at pyrx/PyGe.pyi:3511 and `.def` at PyRxCore/PyGePlane.cpp:57 binds `PyGePlane::signedDistanceTo` (PyRxCore/PyGePlane.h:23), but the body calls `impObj()->distanceTo(pnt)` at PyRxCore/PyGePlane.cpp:118. That resolves to the inherited `AcGeSurface::distanceTo` at M:\Dev\ArxSdk\ARX2026\inc\gesurf.h:54-55 (unsigned distance), not `AcGePlane::signedDistanceTo` at M:\Dev\ArxSdk\ARX2026\inc\geplane.h:46. The sign is lost, so points on opposite sides of the plane return the same positive value.
  Proposed fix: Change PyRxCore/PyGePlane.cpp:118 to `return impObj()->signedDistanceTo(pnt);`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:3498-3500 (binding side) vs PyRxCore/PyGePlane.cpp:58-63 (C++/SDK side)
  Evidence: The single `.pyi` signature `intersectWith(self, val: PyGe.LinearEnt3d | PyGe.Plane | PyGe.BoundedPlane, tol: PyGe.Tol = ...) -> tuple[bool, PyGe.Point3d]` collapses all six `.def` overloads at PyRxCore/PyGePlane.cpp:58-63. `intersectWith1`/`intersectWith2` (PyRxCore/PyGePlane.cpp:121-135) return `tuple(bool, PyGe.Point3d)` for `LinearEnt3d`, but `intersectWith3`/`intersectWith4` (PyRxCore/PyGePlane.cpp:137-151) return `tuple(bool, PyGe.Line3d)` for `Plane` and `intersectWith5`/`intersectWith6` (PyRxCore/PyGePlane.cpp:153-175) return `tuple(bool, PyGe.LineSeg3d)` for `BoundedPlane`, matching the SDK `M:\Dev\ArxSdk\ARX2026\inc\geplane.h:50-55`. The `.pyi` return type is therefore wrong for the `Plane` and `BoundedPlane` overloads.
  Proposed fix: Split the `.pyi` entry into `@overload`s: `LinearEnt3d -> tuple[bool, PyGe.Point3d]`, `Plane -> tuple[bool, PyGe.Line3d]`, and `BoundedPlane -> tuple[bool, PyGe.LineSeg3d]`, each with optional `tol`.

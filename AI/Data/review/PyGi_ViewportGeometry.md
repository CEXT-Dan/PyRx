---
module: PyGi
class: ViewportGeometry
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:1188
binding: PyRxCore/PyGiCommonDraw.cpp:459
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGiCommonDraw.cpp:460 (binding side) vs PyRxCore/PyGiCommonDraw.cpp:470-473 (C++/SDK side)
  Evidence: `.def("className", &PyGiGeometry::className, ...)` at PyRxCore/PyGiCommonDraw.cpp:460 binds the base-class function, which returns `"AcGiGeometry"` at PyRxCore/PyGiCommonDraw.cpp:402-405. The derived `PyGiViewportGeometry::className()` returning `"AcGiViewportGeometry"` at PyRxCore/PyGiCommonDraw.cpp:470-473, declared at PyRxCore/PyGiCommonDraw.h:145, is never bound, so `ViewportGeometry.className()` reports the base class. The `.pyi` stub at pyrx/PyGi.pyi:1195-1196 does not pin the return value, so the mismatch is `.def` vs C++.
  Proposed fix: Change PyRxCore/PyGiCommonDraw.cpp:460 to `&PyGiViewportGeometry::className`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGiCommonDraw.cpp:461 (binding side) vs PyRxCore/PyGiCommonDraw.cpp:475-478 (C++/SDK side)
  Evidence: `.def("desc", &PyGiGeometry::desc, ...)` at PyRxCore/PyGiCommonDraw.cpp:461 binds the base-class function, which returns `PyRxClass(AcGiGeometry::desc(), false)` at PyRxCore/PyGiCommonDraw.cpp:407-410. The derived `PyGiViewportGeometry::desc()` returning `PyRxClass(AcGiViewportGeometry::desc(), false)` at PyRxCore/PyGiCommonDraw.cpp:475-478, declared at PyRxCore/PyGiCommonDraw.h:146, is never bound, so `ViewportGeometry.desc()` returns the `AcGiGeometry` descriptor instead of the `AcGiViewportGeometry` descriptor declared by `ACRX_DECLARE_MEMBERS(AcGiViewportGeometry)` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1897.
  Proposed fix: Change PyRxCore/PyGiCommonDraw.cpp:461 to `&PyGiViewportGeometry::desc`.
- [WARNING] MISSING_BINDING — PyRxCore/PyGiCommonDraw.cpp:459-462 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1899-1947 (C++/SDK side)
  Evidence: The `class_<PyGiViewportGeometry>` chain at PyRxCore/PyGiCommonDraw.cpp:459-462 and the `.pyi` slice at pyrx/PyGi.pyi:1188-1207 bind only `className`/`desc` (plus inherited `PyGi.Geometry` members); no wrappers are declared in PyRxCore/PyGiCommonDraw.h:139-149 for the SDK viewport-specific methods `polylineEye`/`polygonEye` (acgi.h:1899-1902), `polylineDc`/`polygonDc` (acgi.h:1904-1907), `rasterImageDc` (acgi.h:1915-1932), `ownerDrawDc` (acgi.h:1934-1941), or `ownerDraw3d` (acgi.h:1943-1947), nor the `ImageSource` enum (acgi.h:1909-1913). The inherited world-coordinate `polyline`/`polygon` bindings do not cover the distinct eye/DC-coordinate signatures.
  Proposed fix: Add wrappers, `.def` entries, and `.pyi` entries for at least `polylineEye`, `polygonEye`, `polylineDc`, and `polygonDc` (and the `ImageSource` enum); defer `ownerDrawDc`/`ownerDraw3d`/`rasterImageDc` until the `OwnerDraw`/`OwnerDraw3d` types are wrapped, or document their deliberate omission.
- [INFO] TEST_GAP — PyRxCore/PyGiCommonDraw.cpp:459 (binding side) vs AI/Data/classes_without_tests.json:2186-2189 (C++/SDK side)
  Evidence: `PyGi` / `ViewportGeometry` is listed in AI/Data/classes_without_tests.json:2186-2189 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The constructor, `impObj`, and derived `className`/`desc` bodies at PyRxCore/PyGiCommonDraw.cpp:465-486 are otherwise consistent with their declarations at PyRxCore/PyGiCommonDraw.h:142, 145-148.
  Proposed fix: Add a CAD test exercising `ViewportGeometry` (via `ViewportDraw.geometry()`) once the `className`/`desc` bindings and viewport-specific methods are fixed.

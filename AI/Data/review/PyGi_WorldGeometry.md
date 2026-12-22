---
module: PyGi
class: WorldGeometry
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:1239
binding: PyRxCore/PyGiCommonDraw.cpp:425
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGiCommonDraw.cpp:426 (binding side) vs PyRxCore/PyGiCommonDraw.cpp:436-439 (C++/SDK side)
  Evidence: `.def("className", &PyGiGeometry::className, ...)` at PyRxCore/PyGiCommonDraw.cpp:426 binds the base-class function, which returns `"AcGiGeometry"` at PyRxCore/PyGiCommonDraw.cpp:402-405. The wrapper class declares its own `static std::string className()` at PyRxCore/PyGiCommonDraw.h:129, implemented to return `"AcGiWorldGeometry"` at PyRxCore/PyGiCommonDraw.cpp:436-439, for SDK class `AcGiWorldGeometry` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1865. `WorldGeometry.className()` therefore returns the base class name; `pyrx/PyGi.pyi:1246-1247` only declares the `-> str` signature, so the wrong value is invisible in the stub. The sibling `WorldDraw` chain correctly binds `&PyGiWorldDraw::className` at PyRxCore/PyGiCommonDraw.cpp:72.
  Proposed fix: Change PyRxCore/PyGiCommonDraw.cpp:426 to `.def("className", &PyGiWorldGeometry::className, DS.SARGS()).staticmethod("className")`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGiCommonDraw.cpp:427 (binding side) vs PyRxCore/PyGiCommonDraw.cpp:441-444 (C++/SDK side)
  Evidence: `.def("desc", &PyGiGeometry::desc, ...)` at PyRxCore/PyGiCommonDraw.cpp:427 binds the base-class function, which returns `PyRxClass(AcGiGeometry::desc(), false)` at PyRxCore/PyGiCommonDraw.cpp:407-410. The wrapper class declares its own `static PyRxClass desc()` at PyRxCore/PyGiCommonDraw.h:130, implemented to return `PyRxClass(AcGiWorldGeometry::desc(), false)` at PyRxCore/PyGiCommonDraw.cpp:441-444, using the `ACRX_DECLARE_MEMBERS(AcGiWorldGeometry)` descriptor at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1865-1872. `WorldGeometry.desc()` therefore returns the `AcGiGeometry` descriptor instead of `AcGiWorldGeometry`; `pyrx/PyGi.pyi:1248-1249` only declares the `-> PyRx.RxClass` signature. The sibling `WorldDraw` chain correctly binds `&PyGiWorldDraw::desc` at PyRxCore/PyGiCommonDraw.cpp:73.
  Proposed fix: Change PyRxCore/PyGiCommonDraw.cpp:427 to `.def("desc", &PyGiWorldGeometry::desc, DS.SARGS(15560)).staticmethod("desc")`.
- [WARNING] MISSING_BINDING — PyRxCore/PyGiCommonDraw.cpp:425-428 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1878,1886 (C++/SDK side)
  Evidence: The `class_<PyGiWorldGeometry>` chain at PyRxCore/PyGiCommonDraw.cpp:425-428, the wrapper class at PyRxCore/PyGiCommonDraw.h:123-133, and `pyrx/PyGi.pyi:1239-1257` bind only the inherited `Geometry` surface plus `className`/`desc`. No wrapper, `.def`, or `.pyi` entry exists for the SDK `AcGiWorldGeometry`-only methods `setExtents(AcGePoint3d *pNewExtents) const = 0` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1878 and `startAttributesSegment() const` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1886.
  Proposed fix: Add `PyGiWorldGeometry::setExtents` (taking a 2-element `list[PyGe.Point3d]` and forwarding the array pointer, without modifying it) and `PyGiWorldGeometry::startAttributesSegment()` wrappers forwarding to `impObj()`, bind them in `makePyGiWorldGeometryWrapper`, and regenerate `pyrx/PyGi.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyGiCommonDraw.cpp:425 (binding side) vs AI/Data/classes_without_tests.json:2194-2197 (C++/SDK side)
  Evidence: `PyGi` / `WorldGeometry` is listed in `AI/Data/classes_without_tests.json:2194-2197` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The remaining chain is otherwise consistent: `no_init` at PyRxCore/PyGiCommonDraw.cpp:425 matches the raising `__init__` at `pyrx/PyGi.pyi:1240-1244`, and `className`/`desc` are bound as `staticmethod`s matching `pyrx/PyGi.pyi:1246-1249`.
  Proposed fix: Add a CAD test obtaining a `WorldGeometry` via `WorldDraw.geometry()` and asserting `className() == "AcGiWorldGeometry"` and `desc()` is the `AcGiWorldGeometry` descriptor.

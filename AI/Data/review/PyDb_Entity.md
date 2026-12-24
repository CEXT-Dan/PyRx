---
module: PyDb
class: Entity
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:13346
binding: PyRxCore/PyDbEntity.cpp:30
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEntity.cpp:52 (binding side) vs PyRxCore/PyDbEntity.cpp:181 (C++/SDK side)
  Evidence: `.def("setLayer", &PyDbEntity::setLayer5)` binds the `ObjectId` + `doSubents` overload (PyRxCore/PyDbEntity.h:40), but `setLayer5` delegates as `this->setLayer6(newVal, true, false)`, hard-coding `doSubents` to `true` and dropping the caller's argument (cf. `setLayer2` at PyRxCore/PyDbEntity.cpp:166, which forwards `doSubents`). `setLayer6` then forwards to `AcDbEntity::setLayer(AcDbObjectId, doSubents, allowHiddenLayer)` at PyRxCore/PyDbEntity.cpp:186.
  Proposed fix: Change line 181 to `return this->setLayer6(newVal, doSubents, false);`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEntity.cpp:69 (binding side) vs PyRxCore/PyDbEntity.cpp:334 (C++/SDK side)
  Evidence: `.def("setMaterial", &PyDbEntity::setMaterial3)` / `setMaterial4` (PyRxCore/PyDbEntity.cpp:70) bind the `ObjectId` forms of `setMaterial` (PyRxCore/PyDbEntity.h:57-58), but both bodies call `impObj()->setLinetype(newVal.m_id)` / `setLinetype(newVal.m_id, doSubents)` — a copy of `setLinetype3`/`setLinetype4` (PyRxCore/PyDbEntity.cpp:302-310) — instead of `setMaterial`. The SDK overload exists: `AcDbEntity::setMaterial(AcDbObjectId, Adesk::Boolean)` at M:\Dev\ArxSdk\ARX2027\inc\dbmain.h:1903.
  Proposed fix: Change lines 334 and 339 to `impObj()->setMaterial(newVal.m_id)` and `impObj()->setMaterial(newVal.m_id, doSubents)` respectively.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:13492 (binding side) vs PyRxCore/PyDbEntity.cpp:575 (C++/SDK side)
  Evidence: The second `getGripPoints` `@overload` in the pyi returns `tuple[list[PyGe.Point3d], list[int], list[int]]`, identical to the first overload, but the binding `&PyDbEntity::getGripPoints2` (PyRxCore/PyDbEntity.cpp:109) returns `boost::python::list` (PyRxCore/PyDbEntity.h:97) of `PyDbGripData` built from `AcDbGripDataPtrArray` (PyRxCore/PyDbEntity.cpp:578-583), matching the SDK overload `getGripPoints(AcDbGripDataPtrArray&, double, int, const AcGeVector3d&, int)` at M:\Dev\ArxSdk\ARX2027\inc\dbmain.h:2085-2087.
  Proposed fix: Change the second pyi overload (pyrx/PyDb.pyi:13492-13494) to return `list[PyDb.GripData]`.
- [BLOCKER] OVERLOAD — pyrx/PyDb.pyi:14126 (binding side) vs PyRxCore/PyDbEntity.cpp:56 (C++/SDK side)
  Evidence: The first `setPlotStyleName` `@overload` in the pyi takes no arguments (`def setPlotStyleName(self, /)`), but the bound `&PyDbEntity::setPlotStyleName1` requires two arguments, `const std::string&` and `Adesk::Boolean doSubents` (PyRxCore/PyDbEntity.h:44; PyRxCore/PyDbEntity.cpp:267-270), matching `AcDbEntity::setPlotStyleName(const ACHAR*, Adesk::Boolean)` at M:\Dev\ArxSdk\ARX2027\inc\dbmain.h:1859-1860. No pyi overload exposes the name-string form at all.
  Proposed fix: Replace the zero-argument overload at pyrx/PyDb.pyi:14126 with `def setPlotStyleName(self, newName: str, doSubents: bool, /) -> None:`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:13967 (binding side) vs PyRxCore/PyDbEntity.cpp:87 (C++/SDK side)
  Evidence: Pyi says `def isPlanar(self, /) -> tuple[bool, PyGe.Plane]`, but the binding `&PyDbEntity::isPlanar` returns `Adesk::Boolean` (PyRxCore/PyDbEntity.h:75; PyRxCore/PyDbEntity.cpp:422-425), matching `AcDbEntity::isPlanar() const` at M:\Dev\ArxSdk\ARX2027\inc\dbmain.h:1990, which has no plane out-parameter.
  Proposed fix: Change the pyi return annotation at pyrx/PyDb.pyi:13967 to `-> bool`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:13525 (binding side) vs PyRxCore/PyDbEntity.cpp:88 (C++/SDK side)
  Evidence: Pyi says `def getPlane(self, /) -> tuple[bool, PyGe.Plane]`, but the binding `&PyDbEntity::getPlane` returns only `PyGePlane` (PyRxCore/PyDbEntity.h:76; PyRxCore/PyDbEntity.cpp:427-435): the `AcDb::Planarity` out-parameter from `AcDbEntity::getPlane(AcGePlane&, AcDb::Planarity&)` (M:\Dev\ArxSdk\ARX2027\inc\dbmain.h:1991-1992) is discarded, and `kNonPlanar` is thrown as `eNotApplicable` instead of being returned.
  Proposed fix: Change the pyi return annotation at pyrx/PyDb.pyi:13525 to `-> PyGe.Plane` (and surface `Planarity` only if the wrapper is changed to return it).
- [WARNING] MISSING_BINDING — pyrx/PyDb.pyi:13677 (binding side) vs PyRxCore/PyDbEntity.cpp:112 (C++/SDK side)
  Evidence: Pyi declares `def highlight(self, path: PyDb.FullSubentPath = ..., highlightAll: bool = False, /)`, implying a one-argument `highlight(path)` call, but the chain binds only `highlight1()` with no arguments (PyRxCore/PyDbEntity.cpp:112) and `highlight2(const PyDbFullSubentPath&, const Adesk::Boolean)` requiring both arguments (PyRxCore/PyDbEntity.cpp:113; PyRxCore/PyDbEntity.h:102), with no `arg()` defaults. `highlight(path)` therefore fails at runtime despite the pyi.
  Proposed fix: Bind a one-argument overload delegating to `highlight2(path, false)`, or correct the pyi to two separate overloads (no-args and `(path, highlightAll)`).

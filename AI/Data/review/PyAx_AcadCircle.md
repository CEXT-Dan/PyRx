---
module: PyAx
class: AcadCircle
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2255
binding: PyRxCore/PyAcadEntity.cpp:2252
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadEntity.cpp:2267 vs PyRxCore/PyAcadEntity.cpp:2348
  Evidence: `.def` says `.def("offset", &PyAcadCircle::offset, DS.ARGS())` with no argument, and pyi says `def offset(self, /) -> list[PyAx.AcadEntity]` at pyrx/PyAx.pyi:2271; C++ says `boost::python::list PyAcadCircle::offset(double val) const` at PyRxCore/PyAcadEntity.cpp:2348 (declared at PyRxCore/PyAcadEntity.h:609), forwarding to `PyIAcadCircleImpl::Offset(double val)` at PyRxCore/PyAcadEntityImpl.cpp:2366 and SDK `Offset(double Distance, VARIANT*)` at M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\inc\COM\zaxdb.h:17662. A zero-argument call cannot satisfy the required `double`. Sibling AcadEllipse binds the same shape correctly: `DS.ARGS({ "distance: float" })` at PyRxCore/PyAcadEntity.cpp:2405 and `offset(self, distance: float, /)` at pyrx/PyAx.pyi:3675.
  Proposed fix: Change the `.def` to `DS.ARGS({ "distance: float" })` and fix/regenerate the pyi as `def offset(self, distance: float, /) -> list[PyAx.AcadEntity]: ...`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcadEntity.cpp:2254 vs PyRxCore/PyAcadEntity.h:596
  Evidence: `.def` DS annotation says `"point:PyGe.GePoint3d"` and pyi says `setCenter(self, point: PyGe.GePoint3d, /)` at pyrx/PyAx.pyi:2274; C++ says `void setCenter(const AcGePoint3d& val) const` at PyRxCore/PyAcadEntity.h:596, and `AcGePoint3d` is bound as Python name `"Point3d"` at PyRxCore/PyAcGe.cpp:1906 (class `Point3d` at pyrx/PyGe.pyi:3609; no `GePoint3d` class exists). The getter in the same class returns `PyGe.Point3d` at pyrx/PyAx.pyi:2265, and sibling AcadEllipse uses `PyGe.Point3d` for setCenter at PyRxCore/PyAcadEntity.cpp:2384 / pyrx/PyAx.pyi:3677. Runtime Boost conversion is unaffected, so this is DS.ARGS/pyi-only drift.
  Proposed fix: Change the DS annotation and the pyi annotation to `PyGe.Point3d`.

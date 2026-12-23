---
module: PyAx
class: AcadAttributeReference
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:1877
binding: PyRxCore/PyAcadEntity.cpp:1673
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyAx.pyi:1929 vs PyRxCore/PyAcadEntity.cpp:1843 (header: PyRxCore/PyAcadEntity.h:486)
  Evidence: pyi says `textAlignmentPoint(self, x: float, /) -> PyGe.Point3d`, but the C++ getter is zero-argument (`AcGePoint3d textAlignmentPoint() const`) and the impl `GetTextAlignmentPoint()` (PyRxCore/PyAcadEntityImpl.cpp:1797) calls the zero-argument SDK getter `get_TextAlignmentPoint` (M:\Dev\ArxSdk\ARX2015\inc-x64\axdb.h:28171). The binding registers the same zero-argument function twice: PyRxCore/PyAcadEntity.cpp:1695 with the spurious docstring `DS.ARGS({ "x: float" })` and PyRxCore/PyAcadEntity.cpp:1696 with `DS.ARGS()`. `DS.ARGS` is docstring-only (PyRxCore/PyDocString.h:8-9), so the `x` parameter is not callable; a call following the .pyi raises a wrong-argument-count error.
  Proposed fix: Delete the duplicate `.def("textAlignmentPoint", ..., DS.ARGS({ "x: float" }))` at PyRxCore/PyAcadEntity.cpp:1695, keep the zero-argument binding at :1696, and regenerate the .pyi as `def textAlignmentPoint(self, /) -> PyGe.Point3d: ...`.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:1694 vs PyRxCore/PyAcadEntity.h:477 (implementation: PyRxCore/PyAcadEntity.cpp:1838)
  Evidence: The chain binds only the `obliqueAngle` getter at PyRxCore/PyAcadEntity.cpp:1694, and pyrx/PyAx.pyi:1902 likewise has only the getter. The C++ wrapper `setObliqueAngle(double)` is declared at PyRxCore/PyAcadEntity.h:477, implemented at PyRxCore/PyAcadEntity.cpp:1838-1841 via `PyIAcadAttributeReferenceImpl::SetObliqueAngle` (PyRxCore/PyAcadEntityImpl.cpp:1742-1745), which calls the SDK `put_ObliqueAngle` (M:\Dev\ArxSdk\ARX2015\inc-x64\axdb.h:28144), but no `.def("setObliqueAngle", ...)` exists in the class_<...> chain at PyRxCore/PyAcadEntity.cpp:1673-1725.
  Proposed fix: Add `.def("setObliqueAngle", &PyAcadAttributeReference::setObliqueAngle, DS.ARGS({ "angle: float" }))` next to the `obliqueAngle` binding, mirroring `setRotation`, and regenerate the .pyi.

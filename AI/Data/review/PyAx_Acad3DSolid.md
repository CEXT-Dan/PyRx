---
module: PyAx
class: Acad3DSolid
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:1660
binding: PyRxCore/PyAcadEntity.cpp:2103
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcadEntity.cpp:2117 (binding side) vs PyRxCore/PyAcadEntity.cpp:2204 (C++/SDK side)
  Evidence: pyi says `setPosition(self, val: PyGe.GePoint3d, /)` at pyrx/PyAx.pyi:1687 and `.def` DS.ARGS says `"val:PyGe.GePoint3d"` at PyRxCore/PyAcadEntity.cpp:2117, but C++ takes `const AcGePoint3d& val` at PyRxCore/PyAcadEntity.cpp:2204 (declared PyRxCore/PyAcadEntity.h:572), whose Python counterpart is `PyGe.Point3d` (pyrx/PyGe.pyi:3609; no `PyGe.GePoint3d` exists, cf. `position()`/`sliceSolid()`/`sectionSolid()` using `PyGe.Point3d`).
  Proposed fix: Change DS.ARGS to `"val:PyGe.Point3d"` and regenerate/fix pyrx/PyAx.pyi:1687 to `PyGe.Point3d`.

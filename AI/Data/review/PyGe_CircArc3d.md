---
module: PyGe
class: CircArc3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:519
binding: PyRxCore/PyGeCurve3d.cpp:695
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:605 (binding side) vs PyRxCore/PyGeCurve3d.cpp:946 (C++/SDK side)
  Evidence: pyi says `setAngles(self, val: float, /) -> None` (1 param) at pyrx/PyGe.pyi:605 and the binding's DS.ARGS lists only `"val: float"` at PyRxCore/PyGeCurve3d.cpp:726; C++ does `setAngles(double startAngle, double endAngle)` at PyRxCore/PyGeCurve3d.cpp:946, declared with 2 params at PyRxCore/PyGeCurve3d.h:137, forwarding both to the SDK `setAngles(double startAngle, double endAngle)` at M:\Dev\ArxSdk\ARX2028\inc\gearc3d.h:103. The `.def` binds the correct 2-arg function, so a call per the stub/doc fails at runtime.
  Proposed fix: Change DS.ARGS at PyRxCore/PyGeCurve3d.cpp:726 to `{"startAngle: float", "endAngle: float"}` and regenerate pyrx/PyGe.pyi:605 as `def setAngles(self, startAngle: float, endAngle: float, /) -> None: ...`.
